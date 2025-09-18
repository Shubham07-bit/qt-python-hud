#include "dronehud.h"
#include <QDateTime>
#include <QDebug>
#include <QtMath>

DroneHUD::DroneHUD(QObject *parent)
    : QObject(parent)
    , m_udpSocket(std::make_unique<QUdpSocket>(this))
    , m_connectionTimer(std::make_unique<QTimer>(this))
    , m_heartbeatTimer(std::make_unique<QTimer>(this))
    , m_dataStreamTimer(std::make_unique<QTimer>(this))
{
    // Setup UDP socket
    connect(m_udpSocket.get(), &QUdpSocket::readyRead,
            this, &DroneHUD::processPendingDatagrams);
    
    // Setup connection monitoring timer
    m_connectionTimer->setInterval(1000); // Check every second
    connect(m_connectionTimer.get(), &QTimer::timeout,
            this, &DroneHUD::checkConnection);
    
    // Setup heartbeat timer
    m_heartbeatTimer->setInterval(1000); // Send heartbeat every second
    connect(m_heartbeatTimer.get(), &QTimer::timeout,
            this, &DroneHUD::sendHeartbeat);
    
    // Setup data stream request timer
    m_dataStreamTimer->setInterval(5000); // Request data stream every 5 seconds
    connect(m_dataStreamTimer.get(), &QTimer::timeout,
            this, &DroneHUD::requestDataStream);
    
    qDebug() << "DroneHUD backend initialized";
}

DroneHUD::~DroneHUD()
{
    disconnect();
}

void DroneHUD::connectToDrone(const QString& address, int port)
{
    // Disconnect existing connection
    disconnect();
    
    // Parse address
    m_targetAddress = QHostAddress(address);
    m_targetPort = static_cast<quint16>(port);
    
    // Try to bind to the same port we're connecting to for bidirectional communication
    if (!m_udpSocket->bind(QHostAddress::Any, m_targetPort)) {
        // If that fails, try binding to any available port
        if (!m_udpSocket->bind()) {
            setMessage(QString(" Failed to bind UDP socket: %1")
                       .arg(m_udpSocket->errorString()));
            return;
        }
        qDebug() << "Bound to port:" << m_udpSocket->localPort();
    } else {
        qDebug() << "Bound to target port:" << m_targetPort;
    }
    
    setMessage(QString("🔄 Connecting to %1:%2...").arg(address).arg(port));
    
    // Start connection monitoring and heartbeat
    m_lastMessageTime = QDateTime::currentMSecsSinceEpoch();
    m_connectionTimer->start();
    m_heartbeatTimer->start();
    m_dataStreamTimer->start();
    
    qDebug() << "Attempting connection to" << address << ":" << port;
}

void DroneHUD::disconnect()
{
    m_connectionTimer->stop();
    m_heartbeatTimer->stop();
    m_dataStreamTimer->stop();
    
    if (m_udpSocket->state() == QAbstractSocket::BoundState) {
        m_udpSocket->close();
    }
    
    setConnected(false);
    
    // Reset attitude data
    m_heading.store(0.0f);
    m_pitch.store(0.0f);
    m_roll.store(0.0f);
    
    setMessage("Disconnected from drone");
    
    // Emit all changes
    emit headingChanged(0.0f);
    emit pitchChanged(0.0f);
    emit rollChanged(0.0f);
    
    qDebug() << "Disconnected from drone";
}

void DroneHUD::processPendingDatagrams()
{
    while (m_udpSocket->hasPendingDatagrams()) {
        QByteArray datagram;
        datagram.resize(static_cast<int>(m_udpSocket->pendingDatagramSize()));
        QHostAddress sender;
        quint16 senderPort;
        
        qint64 bytesRead = m_udpSocket->readDatagram(
            datagram.data(), datagram.size(), &sender, &senderPort);
        
        if (bytesRead > 0) {
            qDebug() << "Received" << bytesRead << "bytes from" << sender.toString() << ":" << senderPort;
            // Update last message time
            m_lastMessageTime = QDateTime::currentMSecsSinceEpoch();
            
            // Parse MAVLink messages
            for (int i = 0; i < bytesRead; ++i) {
                uint8_t byte = static_cast<uint8_t>(datagram[i]);
                
                if (mavlink_parse_char(MAVLINK_COMM_0, byte, 
                                     &m_mavlinkMessage, &m_mavlinkStatus)) {
                    // Mark as connected on first valid message
                    if (!m_connected.load()) {
                        setConnected(true);
                        setMessage(QString("✅ Connected to drone at %1:%2")
                                  .arg(m_targetAddress.toString()).arg(m_targetPort));
                    }
                    
                    handleMavlinkMessage(m_mavlinkMessage);
                    
                    // Set connected on first valid message
                    if (!m_connected.load()) {
                        setConnected(true);
                        setMessage(QString("✅ Connected to %1:%2")
                                   .arg(m_targetAddress.toString())
                                   .arg(m_targetPort));
                    }
                }
            }
        }
    }
}

void DroneHUD::handleMavlinkMessage(const mavlink_message_t& msg)
{
    switch (msg.msgid) {
        case MAVLINK_MSG_ID_ATTITUDE: {
            mavlink_attitude_t attitude;
            mavlink_msg_attitude_decode(&msg, &attitude);
            handleAttitudeMessage(attitude);
            break;
        }
        default:
            // Ignore other message types for now
            break;
    }
}

void DroneHUD::handleAttitudeMessage(const mavlink_attitude_t& attitude)
{
    // Convert from radians to degrees
    float heading_deg = qRadiansToDegrees(attitude.yaw);
    float pitch_deg = qRadiansToDegrees(attitude.pitch);
    float roll_deg = qRadiansToDegrees(attitude.roll);
    
    // Normalize heading to 0-360 range
    if (heading_deg < 0) {
        heading_deg += 360.0f;
    }
    
    // Update stored values (thread-safe)
    float old_heading = m_heading.exchange(heading_deg);
    float old_pitch = m_pitch.exchange(pitch_deg);
    float old_roll = m_roll.exchange(roll_deg);
    
    // Emit signals only if values changed significantly (reduce UI updates)
    constexpr float THRESHOLD = 0.1f;
    
    if (qAbs(heading_deg - old_heading) > THRESHOLD) {
        emit headingChanged(heading_deg);
    }
    
    if (qAbs(pitch_deg - old_pitch) > THRESHOLD) {
        emit pitchChanged(pitch_deg);
    }
    
    if (qAbs(roll_deg - old_roll) > THRESHOLD) {
        emit rollChanged(roll_deg);
    }
    
    qDebug() << QString("Attitude: H=%1° P=%2° R=%3°")
                .arg(heading_deg, 0, 'f', 1)
                .arg(pitch_deg, 0, 'f', 1)
                .arg(roll_deg, 0, 'f', 1);
}

void DroneHUD::checkConnection()
{
    qint64 currentTime = QDateTime::currentMSecsSinceEpoch();
    qint64 timeSinceLastMessage = currentTime - m_lastMessageTime;
    
    if (timeSinceLastMessage > CONNECTION_TIMEOUT_MS && m_connected.load()) {
        setConnected(false);
        setMessage(" Connection timeout - no data received");
        qDebug() << "Connection timeout after" << timeSinceLastMessage << "ms";
    }
}

void DroneHUD::setMessage(const QString& message)
{
    if (m_message != message) {
        m_message = message;
        emit messageChanged(m_message);
    }
}

void DroneHUD::setConnected(bool connected)
{
    bool oldValue = m_connected.exchange(connected);
    if (oldValue != connected) {
        emit connectionStatusChanged(connected);
    }
}

void DroneHUD::sendHeartbeat()
{
    if (m_targetPort == 0) return; // Not connected
    
    mavlink_message_t msg;
    uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
    
    // Create heartbeat message
    mavlink_msg_heartbeat_pack(
        1,                          // System ID
        1,                          // Component ID  
        &msg,
        MAV_TYPE_GCS,              // Type: Ground Control Station
        MAV_AUTOPILOT_INVALID,     // Autopilot type
        MAV_MODE_MANUAL_ARMED,     // Base mode
        0,                         // Custom mode
        MAV_STATE_ACTIVE           // System status
    );
    
    // Serialize message
    uint16_t len = mavlink_msg_to_send_buffer(buffer, &msg);
    
    // Send via UDP
    qint64 bytes_sent = m_udpSocket->writeDatagram(
        reinterpret_cast<const char*>(buffer), len, 
        m_targetAddress, m_targetPort);
    
    if (bytes_sent < 0) {
        qDebug() << "Failed to send heartbeat:" << m_udpSocket->errorString();
    } else {
        qDebug() << "Sent heartbeat to" << m_targetAddress.toString() << ":" << m_targetPort << "(" << bytes_sent << "bytes)";
    }
}

void DroneHUD::requestDataStream()
{
    if (m_targetPort == 0) return; // Not connected
    
    mavlink_message_t msg;
    uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
    
    // Request attitude data stream
    mavlink_msg_request_data_stream_pack(
        1,                              // System ID
        1,                              // Component ID
        &msg,
        1,                              // Target system
        1,                              // Target component
        MAV_DATA_STREAM_EXTRA1,         // Stream ID (includes ATTITUDE)
        10,                             // Message rate (Hz)
        1                               // Start/stop (1 = start)
    );
    
    // Serialize message
    uint16_t len = mavlink_msg_to_send_buffer(buffer, &msg);
    
    // Send via UDP
    qint64 bytes_sent = m_udpSocket->writeDatagram(
        reinterpret_cast<const char*>(buffer), len, 
        m_targetAddress, m_targetPort);
    
    if (bytes_sent < 0) {
        qDebug() << "Failed to send data stream request:" << m_udpSocket->errorString();
    } else {
        qDebug() << "Sent data stream request to" << m_targetAddress.toString() << ":" << m_targetPort;
    }
}