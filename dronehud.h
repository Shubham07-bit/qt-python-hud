#pragma once

#include <QObject>
#include <QUdpSocket>
#include <QTimer>
#include <QHostAddress>
#include <atomic>
#include <memory>

// MAVLink includes
#include <mavlink.h>

/**
 * @brief Main backend class for drone HUD application
 * 
 * Handles MAVLink communication and provides real-time attitude data
 * to the QML frontend through Qt properties and signals.
 */
class DroneHUD : public QObject
{
    Q_OBJECT
    
    // Properties exposed to QML
    Q_PROPERTY(float heading READ heading NOTIFY headingChanged)
    Q_PROPERTY(float pitch READ pitch NOTIFY pitchChanged) 
    Q_PROPERTY(float roll READ roll NOTIFY rollChanged)
    Q_PROPERTY(bool isConnected READ isConnected NOTIFY connectionStatusChanged)
    Q_PROPERTY(QString message READ message NOTIFY messageChanged)

public:
    explicit DroneHUD(QObject *parent = nullptr);
    ~DroneHUD();

    // Property getters
    float heading() const { return m_heading.load(); }
    float pitch() const { return m_pitch.load(); }
    float roll() const { return m_roll.load(); }
    bool isConnected() const { return m_connected.load(); }
    QString message() const { return m_message; }

public slots:
    /**
     * @brief Connect to MAVLink source via UDP
     * @param address IP address (e.g., "127.0.0.1")
     * @param port UDP port (e.g., 14550)
     */
    Q_INVOKABLE void connectToDrone(const QString& address, int port);
    
    /**
     * @brief Disconnect from current MAVLink source
     */
    Q_INVOKABLE void disconnect();

signals:
    void headingChanged(float heading);
    void pitchChanged(float pitch);
    void rollChanged(float roll);
    void connectionStatusChanged(bool connected);
    void messageChanged(const QString& message);

private slots:
    void processPendingDatagrams();
    void checkConnection();
    void sendHeartbeat();
    void requestDataStream();

private:
    void handleMavlinkMessage(const mavlink_message_t& msg);
    void handleAttitudeMessage(const mavlink_attitude_t& attitude);
    void setMessage(const QString& message);
    void setConnected(bool connected);
    
    // Network components
    std::unique_ptr<QUdpSocket> m_udpSocket;
    std::unique_ptr<QTimer> m_connectionTimer;
    std::unique_ptr<QTimer> m_heartbeatTimer;
    std::unique_ptr<QTimer> m_dataStreamTimer;
    QHostAddress m_targetAddress;
    quint16 m_targetPort{0};
    
    // Attitude data (thread-safe atomics)
    std::atomic<float> m_heading{0.0f};    // 0-360 degrees
    std::atomic<float> m_pitch{0.0f};      // +-90 degrees
    std::atomic<float> m_roll{0.0f};       // +-180 degrees
    std::atomic<bool> m_connected{false};
    
    // Status
    QString m_message{"Ready to connect. Enter address and port."};
    
    // MAVLink parsing
    mavlink_status_t m_mavlinkStatus{};
    mavlink_message_t m_mavlinkMessage{};
    
    // Connection monitoring
    qint64 m_lastMessageTime{0};
    static constexpr int CONNECTION_TIMEOUT_MS = 5000;
};