import QtQuick
import QtQuick.Controls

ApplicationWindow {
    visible: true
    width: 600
    height: 500
    title: "Drone HUD - Heading Display"

    Column {
        anchors.centerIn: parent
        spacing: 20

        Text {
            text: backend.message
            font.pointSize: 12
            anchors.horizontalCenter: parent.horizontalCenter
            color: "white"
            wrapMode: Text.WordWrap
            width: parent.width - 40
            horizontalAlignment: Text.AlignHCenter
        }

        // Connection Options Panel
        Rectangle {
            width: 450
            height: 120
            color: "#002244"
            border.color: "#00ff00"
            border.width: 2
            radius: 5
            anchors.horizontalCenter: parent.horizontalCenter
            
            Column {
                anchors.centerIn: parent
                spacing: 15
                
                Text {
                    text: "UDP Connection"
                    color: "#00ff00"
                    font.pointSize: 14
                    font.bold: true
                    anchors.horizontalCenter: parent.horizontalCenter
                }
                
                // UDP Connection Row
                Row {
                    spacing: 10
                    anchors.horizontalCenter: parent.horizontalCenter
                    
                    Text {
                        text: "Address:"
                        color: "#00ff00"
                        font.pointSize: 12
                        font.bold: true
                        anchors.verticalCenter: parent.verticalCenter
                    }
                    
                    TextField {
                        id: udpAddress
                        placeholderText: "127.0.0.1"
                        text: "127.0.0.1"
                        width: 120
                        color: "white"
                        background: Rectangle {
                            color: "#003366"
                            border.color: "#00ff00"
                            border.width: 1
                        }
                    }
                    
                    Text {
                        text: "Port:"
                        color: "#00ff00"
                        font.pointSize: 12
                        font.bold: true
                        anchors.verticalCenter: parent.verticalCenter
                    }
                    
                    TextField {
                        id: udpPort
                        placeholderText: "14550"
                        text: "14550"
                        width: 80
                        color: "white"
                        background: Rectangle {
                            color: "#003366"
                            border.color: "#00ff00"
                            border.width: 1
                        }
                    }
                    
                    Button {
                        text: "Connect"
                        width: 80
                        onClicked: backend.connectToDrone(udpAddress.text, parseInt(udpPort.text))
                    }
                }
                
                // Status Row
                Row {
                    spacing: 15
                    anchors.horizontalCenter: parent.horizontalCenter
                    
                    Button {
                        text: "Disconnect"
                        width: 100
                        enabled: backend.isConnected
                        onClicked: backend.disconnect()
                    }
                    
                    Rectangle {
                        width: 20
                        height: 20
                        radius: 10
                        color: backend.isConnected ? "#00ff00" : "#ff0000"
                        
                        Text {
                            anchors.centerIn: parent
                            text: "●"
                            color: "white"
                            font.pointSize: 8
                        }
                    }
                    
                    Text {
                        text: backend.isConnected ? "Connected" : "Disconnected"
                        color: backend.isConnected ? "#00ff00" : "#ff0000"
                        font.pointSize: 12
                        font.bold: true
                        anchors.verticalCenter: parent.verticalCenter
                    }
                }
            }
        }

        // HUD Displays Row
        Row {
            spacing: 40
            anchors.horizontalCenter: parent.horizontalCenter
            
            // Attitude Indicator
            Rectangle {
                width: 200
                height: 200
                color: "transparent"
                
                // Outer frame
                Rectangle {
                    anchors.fill: parent
                    color: "black"
                    radius: width / 2
                    border.color: "#00ff00"
                    border.width: 3
                    opacity: 0.8
                }

                Canvas {
                    id: attitudeCanvas
                    anchors.fill: parent
                    
                    onPaint: {
                        var ctx = getContext("2d");
                        ctx.clearRect(0, 0, width, height);
                        
                        var centerX = width / 2;
                        var centerY = height / 2;
                        var radius = width / 2 - 20;
                        
                        // Save context for clipping
                        ctx.save();
                        ctx.beginPath();
                        ctx.arc(centerX, centerY, radius, 0, 2 * Math.PI);
                        ctx.clip();
                        
                        // Calculate pitch and roll offsets
                        var pitchOffset = -backend.pitch * 2; // Inverted - negative for correct display
                        var rollAngle = -backend.roll * Math.PI / 180; // Inverted - negative for correct roll direction
                        
                        // Sky (blue) and ground (brown) background
                        ctx.save();
                        ctx.translate(centerX, centerY);
                        ctx.rotate(rollAngle);
                        
                        // Sky (upper half) - extended range for ±90° pitch
                        ctx.fillStyle = "#4169E1";
                        ctx.fillRect(-radius * 2, -radius * 4, radius * 4, radius * 4 - pitchOffset);
                        
                        // Ground (lower half) - extended range for ±90° pitch
                        ctx.fillStyle = "#8B4513";
                        ctx.fillRect(-radius * 2, -pitchOffset, radius * 4, radius * 4);
                        
                        // Horizon line
                        ctx.strokeStyle = "#FFFFFF";
                        ctx.lineWidth = 3;
                        ctx.beginPath();
                        ctx.moveTo(-radius, -pitchOffset);
                        ctx.lineTo(radius, -pitchOffset);
                        ctx.stroke();
                        
                        // Pitch lines - extended range for ±90°
                        ctx.strokeStyle = "#FFFFFF";
                        ctx.lineWidth = 1;
                        for (var i = -90; i <= 90; i += 10) {
                            if (i !== 0) {
                                var y = -pitchOffset - (i * 2);
                                var lineWidth = (i % 20 === 0) ? 40 : 20;
                                ctx.beginPath();
                                ctx.moveTo(-lineWidth, y);
                                ctx.lineTo(lineWidth, y);
                                ctx.stroke();
                                
                                                                // Pitch labels
                                if (i % 20 === 0) {
                                    ctx.fillStyle = "#FFFFFF";
                                    ctx.font = "10px sans-serif";
                                    ctx.textAlign = "center";
                                    ctx.fillText(i.toString(), 50, y + 3);  // Show actual value (including negative)
                                    ctx.fillText(i.toString(), -50, y + 3); // Show actual value (including negative)
                                }
                            }
                        }
                        
                        ctx.restore();
                        ctx.restore();
                        
                        // Roll scale markings (rotate with aircraft)
                        ctx.save();
                        ctx.translate(centerX, centerY);
                        ctx.rotate(rollAngle); // Rotate the roll scale with the aircraft
                        ctx.strokeStyle = "#00ff00";
                        ctx.lineWidth = 2;
                        
                        // Draw roll scale from -90 to +90 degrees
                        for (var rollDeg = -90; rollDeg <= 90; rollDeg += 10) {
                            var rollRad = rollDeg * Math.PI / 180;
                            var lineLength = (rollDeg % 30 === 0) ? 15 : 10;
                            var x1 = (radius - lineLength) * Math.sin(rollRad);
                            var y1 = -(radius - lineLength) * Math.cos(rollRad);
                            var x2 = radius * Math.sin(rollRad);
                            var y2 = -radius * Math.cos(rollRad);
                            
                            ctx.lineWidth = (rollDeg % 30 === 0) ? 3 : 1;
                            ctx.beginPath();
                            ctx.moveTo(x1, y1);
                            ctx.lineTo(x2, y2);
                            ctx.stroke();
                        }
                        ctx.restore();
                        
                        // Fixed roll indicator triangle (does not rotate)
                        ctx.fillStyle = "#FFFF00";
                        ctx.beginPath();
                        ctx.moveTo(centerX, centerY - radius + 5);
                        ctx.lineTo(centerX - 5, centerY - radius + 15);
                        ctx.lineTo(centerX + 5, centerY - radius + 15);
                        ctx.closePath();
                        ctx.fill();
                        
                        // Aircraft symbol (fixed in center)
                        ctx.strokeStyle = "#FFFF00";
                        ctx.lineWidth = 3;
                        ctx.beginPath();
                        // Wings
                        ctx.moveTo(centerX - 30, centerY);
                        ctx.lineTo(centerX - 10, centerY);
                        ctx.moveTo(centerX + 10, centerY);
                        ctx.lineTo(centerX + 30, centerY);
                        // Center dot
                        ctx.moveTo(centerX - 5, centerY);
                        ctx.lineTo(centerX + 5, centerY);
                        ctx.stroke();
                    }
                    
                    // Redraw when attitude changes
                    Connections {
                        target: backend
                        function onPitchChanged() { attitudeCanvas.requestPaint(); }
                        function onRollChanged() { attitudeCanvas.requestPaint(); }
                    }
                }
                
                // Attitude values display
                Rectangle {
                    width: 120
                    height: 40
                    color: "black"
                    border.color: "#00ff00"
                    border.width: 2
                    anchors.bottom: parent.bottom
                    anchors.horizontalCenter: parent.horizontalCenter
                    anchors.bottomMargin: -10
                    
                    Column {
                        anchors.centerIn: parent
                        spacing: 2
                        
                        Text {
                            text: "P: " + Math.round(backend.pitch * 10) / 10 + "°"
                            color: "#00ff00"
                            font.pointSize: 10
                            font.bold: true
                            anchors.horizontalCenter: parent.horizontalCenter
                        }
                        
                        Text {
                            text: "R: " + Math.round(backend.roll * 10) / 10 + "°"
                            color: "#00ff00"
                            font.pointSize: 10
                            font.bold: true
                            anchors.horizontalCenter: parent.horizontalCenter
                        }
                    }
                }
            }

            // HUD Compass Display
            Rectangle {
                width: 200
                height: 200
                color: "transparent"
                
                // Outer circle background
                Rectangle {
                    anchors.fill: parent
                    color: "black"
                    radius: width / 2
                    border.color: "#00ff00"
                    border.width: 3
                    opacity: 0.8
                }

                // Compass markings and labels
                Canvas {
                    id: compassCanvas
                    anchors.fill: parent
                    
                    onPaint: {
                        var ctx = getContext("2d");
                        ctx.clearRect(0, 0, width, height);
                        
                        var centerX = width / 2;
                        var centerY = height / 2;
                        var radius = width / 2 - 20;
                        
                        // Draw compass ring
                        ctx.strokeStyle = "#00ff00";
                        ctx.lineWidth = 2;
                        ctx.beginPath();
                        ctx.arc(centerX, centerY, radius, 0, 2 * Math.PI);
                        ctx.stroke();
                        
                        // Draw degree markings
                        ctx.strokeStyle = "#00ff00";
                        for (var i = 0; i < 360; i += 10) {
                            var angle = (i - 90) * Math.PI / 180; // -90 to start from North
                            var x1 = centerX + (radius - 10) * Math.cos(angle);
                            var y1 = centerY + (radius - 10) * Math.sin(angle);
                            var x2 = centerX + radius * Math.cos(angle);
                            var y2 = centerY + radius * Math.sin(angle);
                            
                            ctx.lineWidth = (i % 30 === 0) ? 3 : 1;
                            ctx.beginPath();
                            ctx.moveTo(x1, y1);
                            ctx.lineTo(x2, y2);
                            ctx.stroke();
                        }
                        
                        // Draw cardinal direction labels
                        ctx.fillStyle = "#00ff00";
                        ctx.font = "bold 16px sans-serif";
                        ctx.textAlign = "center";
                        ctx.textBaseline = "middle";
                        
                        // North
                        ctx.fillText("N", centerX, centerY - radius + 15);
                        // East  
                        ctx.fillText("E", centerX + radius - 15, centerY);
                        // South
                        ctx.fillText("S", centerX, centerY + radius - 15);
                        // West
                        ctx.fillText("W", centerX - radius + 15, centerY);
                        
                        // Draw heading needle
                        ctx.save();
                        ctx.translate(centerX, centerY);
                        ctx.rotate(backend.heading * Math.PI / 180); // Direct heading rotation (0° = North)
                        
                        // Main needle
                        ctx.fillStyle = "#ff0000";
                        ctx.strokeStyle = "#ff0000";
                        ctx.lineWidth = 3;
                        ctx.beginPath();
                        ctx.moveTo(0, -radius + 30);
                        ctx.lineTo(-8, -10);
                        ctx.lineTo(0, -radius + 15);
                        ctx.lineTo(8, -10);
                        ctx.closePath();
                        ctx.fill();
                        
                        // Needle tail
                        ctx.fillStyle = "#ffffff";
                        ctx.beginPath();
                        ctx.moveTo(-4, 10);
                        ctx.lineTo(0, radius - 40);
                        ctx.lineTo(4, 10);
                        ctx.closePath();
                        ctx.fill();
                        
                        ctx.restore();
                        
                        // Center dot
                        ctx.fillStyle = "#ff0000";
                        ctx.beginPath();
                        ctx.arc(centerX, centerY, 5, 0, 2 * Math.PI);
                        ctx.fill();
                    }
                    
                    // Redraw when heading changes
                    Connections {
                        target: backend
                        function onHeadingChanged() {
                            compassCanvas.requestPaint();
                        }
                    }
                }
                
                // Heading value display
                Rectangle {
                    width: 80
                    height: 30
                    color: "black"
                    border.color: "#00ff00"
                    border.width: 2
                    anchors.bottom: parent.bottom
                    anchors.horizontalCenter: parent.horizontalCenter
                    anchors.bottomMargin: -10
                    
                    Text {
                        anchors.centerIn: parent
                        text: Math.round(backend.heading) + "°"
                        color: "#00ff00"
                        font.pointSize: 14
                        font.bold: true
                    }
                }
            }
        }
    }
    
    // Dark background for HUD effect
    Rectangle {
        anchors.fill: parent
        color: "#001122"
        z: -1
    }
}
