#include "blemanager.h"
#include "enums.h"
#include <QDebug>
#include <QTimer>
#include "logger.h"
#include <QMap>

AirpodsTrayApp::Enums::AirPodsModel getModelName(quint16 modelId)
{
    using namespace AirpodsTrayApp::Enums;
    static const QMap<quint16, AirPodsModel> modelMap = {
        {0x0220, AirPodsModel::AirPods1},
        {0x0F20, AirPodsModel::AirPods2},
        {0x1320, AirPodsModel::AirPods3},
        {0x1920, AirPodsModel::AirPods4},
        {0x1B20, AirPodsModel::AirPods4ANC},
        {0x0A20, AirPodsModel::AirPodsMaxLightning},
        {0x1F20, AirPodsModel::AirPodsMaxUSBC},
        {0x0E20, AirPodsModel::AirPodsPro},
        {0x1420, AirPodsModel::AirPodsPro2Lightning},
        {0x2420, AirPodsModel::AirPodsPro2USBC},
        {0x2720, AirPodsModel::AirPodsPro3}
    };

    return modelMap.value(modelId, AirPodsModel::Unknown);
}

QString getColorName(quint8 colorId)
{
    switch (colorId)
    {
    case 0x00:
        return "White";
    case 0x01:
        return "Black";
    case 0x02:
        return "Red";
    case 0x03:
        return "Blue";
    case 0x04:
        return "Pink";
    case 0x05:
        return "Gray";
    case 0x06:
        return "Silver";
    case 0x07:
        return "Gold";
    case 0x08:
        return "Rose Gold";
    case 0x09:
        return "Space Gray";
    case 0x0A:
        return "Dark Blue";
    case 0x0B:
        return "Light Blue";
    case 0x0C:
        return "Yellow";
    default:
        return "Unknown";
    }
}

namespace
{
// BlueZ holds a discovery session open for as long as the agent is running, and
// the kernel will not re-arm the passive accept-list scan while any discovery
// session is active (see hci_update_passive_scan_sync). A permanently running
// scan therefore starves *every other* bonded LE device - mice, keyboards - of
// the passive scan they rely on to auto-reconnect. Scan in bounded windows and
// idle in between, so the kernel periodically gets the adapter back.
constexpr int kScanWindowMs = 4000;
constexpr int kIdleGapMs = 8000;

// No window starts sooner than this after the last one ended. Qt stops
// discovery without waiting, and BlueZ's Discovering flag stays true for a
// moment after (10-31 ms measured). A window started in that moment finds the
// flag set, so Qt takes it for another program's scan and never stops discovery
// again, which starves the other devices for good. The cached devices also
// still carry an RSSI then, and pass as live.
// (diary decision 2026-12-14: a settling wait between scan windows)
constexpr int kSettleMs = 300;
}

BleManager::BleManager(QObject *parent) : QObject(parent)
{
    discoveryAgent = new QBluetoothDeviceDiscoveryAgent(this);
    discoveryAgent->setLowEnergyDiscoveryTimeout(kScanWindowMs);

    rescanTimer = new QTimer(this);
    rescanTimer->setSingleShot(true);
    connect(rescanTimer, &QTimer::timeout, this, &BleManager::beginScanWindow);

    connect(discoveryAgent, &QBluetoothDeviceDiscoveryAgent::deviceDiscovered,
            this, &BleManager::onDeviceReported);
    // Once a device is known within a window, its later advertisements arrive
    // here and not through deviceDiscovered.
    connect(discoveryAgent, &QBluetoothDeviceDiscoveryAgent::deviceUpdated,
            this, &BleManager::onDeviceReported);
    connect(discoveryAgent, &QBluetoothDeviceDiscoveryAgent::finished,
            this, &BleManager::onScanFinished);
    connect(discoveryAgent, &QBluetoothDeviceDiscoveryAgent::errorOccurred,
            this, &BleManager::onErrorOccurred);
}

BleManager::~BleManager()
{
    delete discoveryAgent;
}

void BleManager::beginScanWindow()
{
    if ((!scanRequested && !readPending) || discoveryAgent->isActive())
        return;
    discoveryAgent->start(QBluetoothDeviceDiscoveryAgent::LowEnergyMethod);
}

void BleManager::beginScanWindowWhenSettled()
{
    const qint64 wait = sinceWindowEnded.isValid() ? kSettleMs - sinceWindowEnded.elapsed() : 0;
    if (wait > 0)
    {
        rescanTimer->start(static_cast<int>(wait));
        return;
    }
    rescanTimer->stop();
    beginScanWindow();
}

void BleManager::cancelScanWindow()
{
    if (!discoveryAgent->isActive())
        return;
    // Emits canceled, not finished, so onScanFinished does not run.
    discoveryAgent->stop();
    sinceWindowEnded.start();
}

void BleManager::startScan()
{
    LOG_DEBUG("Starting BLE scan...");
    scanRequested = true;
    beginScanWindowWhenSettled();
}

void BleManager::stopScan()
{
    LOG_DEBUG("Stopping BLE scan...");
    scanRequested = false;
    rescanTimer->stop();
    cancelScanWindow();
    failRead();
}

bool BleManager::beginRead()
{
    if (readPending)
        return true;
    if (sinceReadFailed.isValid() && sinceReadFailed.elapsed() < kIdleGapMs)
        return false;

    readPending = true;
    // A running window is replaced, not joined: BlueZ often reports the pods
    // only once, at the start of a window.
    // (diary decision 2026-12-14: a status read gets its own scan window)
    cancelScanWindow();
    beginScanWindowWhenSettled();
    return true;
}

void BleManager::endRead()
{
    readPending = false;
}

bool BleManager::isReading() const
{
    return readPending;
}

void BleManager::failRead()
{
    if (!readPending)
        return;
    readPending = false;
    sinceReadFailed.start();
    emit readHeardNothing();
}

bool BleManager::isScanning() const
{
    // True across the idle gap too: callers use this to mean "we are in a
    // scanning state", not "the radio is scanning this instant".
    return scanRequested || readPending || discoveryAgent->isActive();
}

void BleManager::onDeviceReported(const QBluetoothDeviceInfo &info)
{
    // A window opens with the devices BlueZ has cached, whose data can be long
    // out of date. Only the missing RSSI, which Qt gives as 0, tells them from
    // a live advertisement. That fails while another program is scanning: BlueZ
    // then keeps an RSSI on cached devices too, and one passes as live.
    // (diary decision 2026-12-14: reports without an RSSI dropped)
    if (info.rssi() == 0)
        return;

    // Check for Apple's manufacturer ID (0x004C)
    if (info.manufacturerData().contains(0x004C))
    {
        QByteArray data = info.manufacturerData().value(0x004C);
        // Ensure data reaches the last byte read below, data[10], and starts with prefix 0x07 (indicates Proximity Pairing Message)
        if (data.size() >= 11 && data[0] == 0x07)
        {
            QString address = info.address().toString();
            BleInfo deviceInfo;
            deviceInfo.name = info.name().isEmpty() ? "AirPods" : info.name();
            deviceInfo.address = address;
            deviceInfo.rawData = data.left(data.size() - 16);
            deviceInfo.encryptedPayload = data.mid(data.size() - 16);

            // data[1] is the length of the data, so we can skip it

            // Check if pairing mode is paired (0x01) or pairing (0x00)
            if (data[2] == 0x00)
            {
                return; // Skip pairing mode devices (the values are differently structured)
            }

            
            // Parse device model (big-endian: high byte at data[3], low byte at data[4])
            deviceInfo.modelName = getModelName(static_cast<quint16>(data[4]) | (static_cast<quint8>(data[3]) << 8));

            // Status byte for primary pod and other flags
            quint8 status = static_cast<quint8>(data[5]);
            deviceInfo.status = status;

            // Pods battery byte (upper nibble: one pod, lower nibble: other pod)
            quint8 podsBatteryByte = static_cast<quint8>(data[6]);

            // Flags and case battery byte (upper nibble: case battery, lower nibble: flags)
            quint8 flagsAndCaseBattery = static_cast<quint8>(data[7]);

            // Lid open counter and device color
            quint8 lidIndicator = static_cast<quint8>(data[8]);
            deviceInfo.color = getColorName((quint8)(data[9]));

            deviceInfo.hostStatus = decodeHostStatus(static_cast<quint8>(data[10]));

            // Next: Encrypted Payload: 16 bytes

            // Determine primary pod (bit 5 of status) and value flipping
            bool primaryLeft = (status & 0x20) != 0; // Bit 5: 1 = left primary, 0 = right primary
            bool areValuesFlipped = !primaryLeft;    // Flipped when right pod is primary

            deviceInfo.primaryLeft = primaryLeft; // Store primary pod information

            // Parse battery levels
            int leftNibble = areValuesFlipped ? (podsBatteryByte >> 4) & 0x0F : podsBatteryByte & 0x0F;
            int rightNibble = areValuesFlipped ? podsBatteryByte & 0x0F : (podsBatteryByte >> 4) & 0x0F;
            deviceInfo.leftPodBattery = (leftNibble == 15) ? -1 : leftNibble * 10;
            deviceInfo.rightPodBattery = (rightNibble == 15) ? -1 : rightNibble * 10;
            int caseNibble = flagsAndCaseBattery & 0x0F; // Extracts lower nibble
            deviceInfo.caseBattery = (caseNibble == 15) ? -1 : caseNibble * 10;

            // Parse charging statuses from flags (uper 4 bits of data[7])
            quint8 flags = (flagsAndCaseBattery >> 4) & 0x0F;                                        // Extracts lower nibble
            deviceInfo.rightCharging = areValuesFlipped ? (flags & 0x01) != 0 : (flags & 0x02) != 0; // Depending on primary, bit 0 or 1
            deviceInfo.leftCharging = areValuesFlipped ? (flags & 0x02) != 0 : (flags & 0x01) != 0;  // Depending on primary, bit 1 or 0
            deviceInfo.caseCharging = (flags & 0x04) != 0;                                           // bit 2

            // Additional status flags from status byte (data[5])
            deviceInfo.isThisPodInTheCase = (status & 0x40) != 0; // Bit 6
            deviceInfo.isOnePodInCase = (status & 0x10) != 0;     // Bit 4
            deviceInfo.areBothPodsInCase = (status & 0x04) != 0;  // Bit 2

            // In-ear detection with XOR logic
            bool xorFactor = areValuesFlipped ^ deviceInfo.isThisPodInTheCase;
            deviceInfo.isLeftPodInEar = xorFactor ? (status & 0x08) != 0 : (status & 0x02) != 0;  // Bit 3 or 1
            deviceInfo.isRightPodInEar = xorFactor ? (status & 0x02) != 0 : (status & 0x08) != 0; // Bit 1 or 3

            // Determine primary and secondary in-ear status
            deviceInfo.isPrimaryInEar = primaryLeft ? deviceInfo.isLeftPodInEar : deviceInfo.isRightPodInEar;
            deviceInfo.isSecondaryInEar = primaryLeft ? deviceInfo.isRightPodInEar : deviceInfo.isLeftPodInEar;

            // Microphone status
            deviceInfo.isLeftPodMicrophone = primaryLeft ^ deviceInfo.isThisPodInTheCase;
            deviceInfo.isRightPodMicrophone = !primaryLeft ^ deviceInfo.isThisPodInTheCase;

            deviceInfo.lidOpenCounter = lidIndicator & 0x07; // Extract bits 0-2 (count)
            quint8 lidState = static_cast<quint8>((lidIndicator >> 3) & 0x01); // Extract bit 3 (lid state)
            if (deviceInfo.isThisPodInTheCase) {
                deviceInfo.lidState = static_cast<BleInfo::LidState>(lidState);
            }

            // Update timestamp
            deviceInfo.lastSeen = QDateTime::currentDateTime();

            emit deviceFound(deviceInfo); // Emit signal for device found
        }
    }
}

void BleManager::onScanFinished()
{
    sinceWindowEnded.start();

    // Idle before the next window so BlueZ drops the discovery session and the
    // kernel can re-arm passive scanning for other bonded devices.
    if (scanRequested)
    {
        rescanTimer->start(kIdleGapMs);
    }
    failRead();
}

void BleManager::onErrorOccurred(QBluetoothDeviceDiscoveryAgent::Error error)
{
    LOG_ERROR("BLE scan error occurred:" << error);
    stopScan();
}
