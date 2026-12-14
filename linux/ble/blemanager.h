#ifndef BLEMANAGER_H
#define BLEMANAGER_H

#include <QObject>
#include <QBluetoothDeviceDiscoveryAgent>
#include <QMap>
#include <QString>
#include <QDateTime>
#include <QElapsedTimer>
#include "enums.h"

class QTimer;

// What the AirPods say in their proximity pairing message about the devices
// they are connected to: one byte, read by its bits.
//   bits 3..2  number of connected hosts
//   bits 1..0  audio: 0 idle, 1 music, 2 call, 3 ringing
//   bits 7..4  meaning unknown; a byte with any of them set is not understood
// The layout is from upstream pull request 979, and agrees with AirPods Pro 3
// observed here with an iPhone: 0x09 while it plays, 0x08 while it is paused.
// Call and ringing have not been observed here.
struct HostStatus
{
    enum class Audio : quint8
    {
        Idle = 0,
        Music = 1,
        Call = 2,
        Ringing = 3,
        Unknown,
    };

    Audio audio = Audio::Unknown;
    int hosts = -1; // -1 when the byte is not understood
    quint8 raw = 0;

    constexpr bool operator==(const HostStatus &) const = default;
};

constexpr HostStatus decodeHostStatus(quint8 byte)
{
    if (byte & 0xF0)
        return {HostStatus::Audio::Unknown, -1, byte};
    return {static_cast<HostStatus::Audio>(byte & 0x03), (byte >> 2) & 0x03, byte};
}

static_assert(decodeHostStatus(0x00) == HostStatus{HostStatus::Audio::Idle, 0, 0x00});
static_assert(decodeHostStatus(0x04) == HostStatus{HostStatus::Audio::Idle, 1, 0x04});
static_assert(decodeHostStatus(0x05) == HostStatus{HostStatus::Audio::Music, 1, 0x05});
static_assert(decodeHostStatus(0x06) == HostStatus{HostStatus::Audio::Call, 1, 0x06});
static_assert(decodeHostStatus(0x07) == HostStatus{HostStatus::Audio::Ringing, 1, 0x07});
static_assert(decodeHostStatus(0x08) == HostStatus{HostStatus::Audio::Idle, 2, 0x08});
static_assert(decodeHostStatus(0x09) == HostStatus{HostStatus::Audio::Music, 2, 0x09});
static_assert(decodeHostStatus(0x0F) == HostStatus{HostStatus::Audio::Ringing, 3, 0x0F});
static_assert(decodeHostStatus(0x10) == HostStatus{HostStatus::Audio::Unknown, -1, 0x10});
static_assert(decodeHostStatus(0x85) == HostStatus{HostStatus::Audio::Unknown, -1, 0x85});

class BleInfo
{
public:
    QString name;
    QString address;
    int leftPodBattery = -1; // -1 indicates not available
    int rightPodBattery = -1;
    int caseBattery = -1;
    bool leftCharging = false;
    bool rightCharging = false;
    bool caseCharging = false;
    AirpodsTrayApp::Enums::AirPodsModel modelName = AirpodsTrayApp::Enums::AirPodsModel::Unknown;
    quint8 lidOpenCounter = 0;
    QString color = "Unknown"; // Default color
    quint8 status = 0;
    QByteArray rawData;
    QByteArray encryptedPayload; // 16 bytes of encrypted payload

    // Additional status flags from Kotlin version
    bool isLeftPodInEar = false;
    bool isRightPodInEar = false;
    bool isPrimaryInEar = false;
    bool isSecondaryInEar = false;
    bool isLeftPodMicrophone = false;
    bool isRightPodMicrophone = false;
    bool isThisPodInTheCase = false;
    bool isOnePodInCase = false;
    bool areBothPodsInCase = false;
    bool primaryLeft = true; // True if left pod is primary, false if right pod is primary

    // Lid state enumeration
    enum class LidState
    {
        OPEN = 0x0,
        CLOSED = 0x1,
        UNKNOWN,
    } lidState = LidState::UNKNOWN;

    HostStatus hostStatus;

    QDateTime lastSeen; // Timestamp of last detection
};

class BleManager : public QObject
{
    Q_OBJECT
public:
    explicit BleManager(QObject *parent = nullptr);
    ~BleManager();

    void startScan();
    void stopScan();
    bool isScanning() const;

    // Asks for a status heard from now on, in a whole scan window of its own,
    // whether or not the background scan is running. Every live report goes out
    // through deviceFound as usual; the caller calls endRead() on the one it was
    // waiting for, and readHeardNothing is emitted if that never happens.
    // Returns false, and starts nothing, where the last read heard nothing and
    // the idle gap after it has not passed: a read per player event would
    // otherwise leave other Bluetooth devices no gap to reconnect in.
    // (diary decision 2026-12-14: a read that hears nothing holds off the next)
    bool beginRead();
    void endRead();
    bool isReading() const;

private slots:
    void onDeviceReported(const QBluetoothDeviceInfo &info);
    void onScanFinished();
    void onErrorOccurred(QBluetoothDeviceDiscoveryAgent::Error error);

signals:
    void deviceFound(const BleInfo &device);
    // The read's window ended, or the scan was stopped or failed.
    void readHeardNothing();

private:
    void beginScanWindow();
    void beginScanWindowWhenSettled();
    void cancelScanWindow();
    void failRead();

    QBluetoothDeviceDiscoveryAgent *discoveryAgent;
    QTimer *rescanTimer = nullptr;
    bool scanRequested = false;
    bool readPending = false;
    QElapsedTimer sinceWindowEnded;
    QElapsedTimer sinceReadFailed;
};

#endif // BLEMANAGER_H