import QtQuick
import QtQuick.Layouts
import org.kde.plasma.plasmoid
import org.kde.plasma.components 3.0 as PlasmaComponents
import org.kde.kirigami as Kirigami
import org.kde.plasma.plasma5support as Plasma5Support

PlasmoidItem {
    id: root

    property date selectedDate: new Date()
    property var taskData: ({})
    property string filePath: "/home/yohanesokta/Documents/Code/todolist/task.json"
    property bool showControls: false
    property string lastModified: ""

    function formatDate(date) {
        const days = ["Minggu", "Senin", "Selasa", "Rabu", "Kamis", "Jumat", "Sabtu"];
        return days[date.getDay()] + " " + date.getDate();
    }

    function loadTasks() {
        executableSource.connectSource("cat " + filePath);
    }

    function checkFileChange() {
        executableSource.connectSource("stat -c %Y " + filePath);
    }

    function getTasksForSelectedDate() {
        const key = selectedDate.getDate() + "/" + (selectedDate.getMonth() + 1) + "/" + selectedDate.getFullYear();
        const tasks = taskData[key] || {};
        let list = [];
        for (let time in tasks) {
            list.push({ time: time, desc: tasks[time] });
        }
        list.sort((a, b) => a.time.localeCompare(b.time));
        return list;
    }

    Component.onCompleted: {
        loadTasks();
        refreshTimer.start();
    }

    Timer {
        id: refreshTimer
        interval: 2000
        repeat: true
        onTriggered: checkFileChange()
    }

    compactRepresentation: PlasmaComponents.Label {
        text: "Koctask"
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
    }

    fullRepresentation: Item {
        id: container
        Layout.minimumWidth: Kirigami.Units.gridUnit * 22
        Layout.minimumHeight: Kirigami.Units.gridUnit * 28

        MouseArea {
            anchors.fill: parent
            hoverEnabled: true
            onEntered: root.showControls = true
            onExited: root.showControls = false
            propagateComposedEvents: true
            onPressed: (mouse) => mouse.accepted = false
        }

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: Kirigami.Units.largeSpacing
            spacing: Kirigami.Units.largeSpacing

            RowLayout {
                Layout.fillWidth: true
                
                PlasmaComponents.Button {
                    icon.name: "go-previous"
                    flat: true
                    visible: root.showControls || hovered
                    onClicked: {
                        var d = new Date(selectedDate);
                        d.setDate(d.getDate() - 1);
                        selectedDate = d;
                    }
                }

                PlasmaComponents.Label {
                    Layout.fillWidth: true
                    horizontalAlignment: Text.AlignHCenter
                    text: formatDate(selectedDate)
                    font.bold: true
                    font.pointSize: 13
                    color: "#ffffff"
                }

                PlasmaComponents.Button {
                    icon.name: "go-next"
                    flat: true
                    visible: root.showControls || hovered
                    onClicked: {
                        var d = new Date(selectedDate);
                        d.setDate(d.getDate() + 1);
                        selectedDate = d;
                    }
                }
            }

            ListView {
                id: taskListView
                Layout.fillWidth: true
                Layout.fillHeight: true
                clip: true
                model: getTasksForSelectedDate()
                spacing: Kirigami.Units.mediumSpacing
                
                delegate: Item {
                    width: taskListView.width
                    height: contentColumn.height + Kirigami.Units.gridUnit
                    
                    Rectangle {
                        anchors.fill: parent
                        color: Kirigami.Theme.backgroundColor
                        radius: 6
                        border.color: Kirigami.Theme.alternateBackgroundColor
                        border.width: 1

                        ColumnLayout {
                            id: contentColumn
                            anchors.left: parent.left
                            anchors.right: parent.right
                            anchors.verticalCenter: parent.verticalCenter
                            anchors.margins: Kirigami.Units.largeSpacing
                            
                            RowLayout {
                                spacing: Kirigami.Units.largeSpacing
                                
                                Rectangle {
                                    width: Kirigami.Units.gridUnit * 3
                                    height: Kirigami.Units.gridUnit * 1.5
                                    color: Kirigami.Theme.highlightColor
                                    radius: 4
                                    
                                    PlasmaComponents.Label {
                                        anchors.centerIn: parent
                                        text: modelData.time
                                        color: "white"
                                        font.bold: true
                                        font.pointSize: 9
                                    }
                                }
                                
                                PlasmaComponents.Label {
                                    Layout.fillWidth: true
                                    text: modelData.desc
                                    wrapMode: Text.WordWrap
                                    font.pointSize: 10
                                }
                            }
                        }
                    }
                }
            }

            RowLayout {
                Layout.fillWidth: true
                
                PlasmaComponents.Button {
                    text: "Refresh"
                    icon.name: "view-refresh"
                    flat: true
                    visible: root.showControls || hovered
                    onClicked: loadTasks()
                }

                Item { Layout.fillWidth: true }

                PlasmaComponents.Button {
                    text: "Edit"
                    icon.name: "edit-entry"
                    flat: true
                    visible: root.showControls || hovered
                    onClicked: {
                        let path = Qt.resolvedUrl("..").toString().replace("file://", "");
                        executableSource.connectSource(path + "/bin/task");
                    }
                }
            }
        }
    }

    Plasma5Support.DataSource {
        id: executableSource
        engine: "executable"
        connectedSources: []
        onNewData: (sourceName, data) => {
            if (sourceName.startsWith("cat ")) {
                try {
                    taskData = JSON.parse(data["stdout"]);
                } catch (e) {
                    taskData = {};
                }
            } else if (sourceName.startsWith("stat ")) {
                let currentMod = data["stdout"].trim();
                if (root.lastModified !== "" && root.lastModified !== currentMod) {
                    loadTasks();
                }
                root.lastModified = currentMod;
            }
            disconnectSource(sourceName);
        }
    }
}
