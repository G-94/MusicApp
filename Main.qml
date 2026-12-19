import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Window

ApplicationWindow {
    id: window
    width: 390
    height: 844
    minimumWidth: 320
    minimumHeight: 650
    visible: true
    title: "Розовый ток — прототип"
    color: theme.background

    Theme { id: theme }

    // The controls are purely visual. Connect your C++ player and navigation later.
    component IconButton: Rectangle {
        id: button
        property url iconSource
        property color iconColor: theme.icon
        property color normalColor: "transparent"
        property real iconSize: 23
        signal clicked()
        implicitWidth: 44
        implicitHeight: 44
        radius: width / 2
        color: mouse.pressed ? theme.pressed : normalColor
        Icon {
            anchors.centerIn: parent
            width: button.iconSize; height: button.iconSize
            source: button.iconSource
            tint: button.iconColor
        }
        MouseArea { id: mouse; anchors.fill: parent; onClicked: button.clicked() }
    }

    component NavItem: Item {
        id: navItem
        property url iconSource
        property string label
        property bool active: false
        signal clicked()
        implicitHeight: 56
        Column {
            anchors.centerIn: parent
            spacing: 5
            Icon {
                width: 20; height: 20
                anchors.horizontalCenter: parent.horizontalCenter
                source: navItem.iconSource
                tint: navItem.active ? theme.accent : theme.iconMuted
            }
            Text {
                anchors.horizontalCenter: parent.horizontalCenter
                text: navItem.label
                color: navItem.active ? theme.accent : theme.textMuted
                font.pixelSize: 10
                font.weight: navItem.active ? Font.DemiBold : Font.Normal
            }
        }
        MouseArea { anchors.fill: parent; onClicked: navItem.clicked() }
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        // Flickable protects the layout on shorter screens and in landscape.
        Flickable {
            id: contentArea
            Layout.fillWidth: true
            Layout.fillHeight: true
            contentWidth: width
            contentHeight: content.implicitHeight + 44
            clip: true
            boundsBehavior: Flickable.StopAtBounds
            ScrollBar.vertical: ScrollBar { policy: ScrollBar.AsNeeded }

            ColumnLayout {
                id: content
                x: 22; y: 22
                width: contentArea.width - 44
                spacing: 0

                RowLayout {
                    Layout.fillWidth: true
                    Layout.bottomMargin: 18
                    ColumnLayout {
                        spacing: 7
                        Text {
                            text: "МУЗЫКА БЕЗ ЛИШНЕГО"
                            color: theme.textMuted
                            font.pixelSize: 10
                            font.letterSpacing: 1.2
                            font.weight: Font.DemiBold
                        }
                        Text {
                            text: "На своей волне"
                            color: theme.text
                            font.pixelSize: 28
                            font.bold: true
                            font.letterSpacing: -0.8
                        }
                        Text {
                            text: "Слушай то, что важно тебе"
                            color: theme.textMuted
                            font.pixelSize: 12
                        }
                    }
                    Item { Layout.fillWidth: true }
                    Text { text: "✳"; color: theme.accent; font.pixelSize: 28; Layout.alignment: Qt.AlignTop }
                }

                Rectangle {
                    id: searchBox
                    Layout.fillWidth: true
                    Layout.preferredHeight: 46
                    Layout.bottomMargin: 18
                    radius: 12
                    color: theme.surface
                    RowLayout {
                        anchors.fill: parent
                        anchors.leftMargin: 14; anchors.rightMargin: 14
                        spacing: 10
                        Icon { source: "icons/search.svg"; width: 19; height: 19; tint: theme.iconMuted }
                        TextField {
                            Layout.fillWidth: true
                            color: theme.text
                            placeholderTextColor: theme.textMuted
                            placeholderText: "Треки, артисты, альбомы"
                            font.pixelSize: 13
                            background: Item { }
                            // No search logic in this prototype.
                        }
                    }
                }

                Rectangle {
                    id: player
                    Layout.fillWidth: true
                    Layout.preferredHeight: 405
                    radius: 24
                    color: theme.surface

                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 18
                        spacing: 0
                        RowLayout {
                            Layout.fillWidth: true
                            Text {
                                text: "СЕЙЧАС ИГРАЕТ"
                                color: theme.textMuted
                                font.pixelSize: 10
                                font.letterSpacing: 1.1
                                font.weight: Font.DemiBold
                            }
                            Item { Layout.fillWidth: true }
                            Text { text: "···"; color: theme.textMuted; font.pixelSize: 20 }
                        }

                        // Decorative geometry is a separate QML component/layer.
                        PlayerGeometry {
                            Layout.alignment: Qt.AlignHCenter
                            Layout.preferredWidth: 158
                            Layout.preferredHeight: 158
                            lineColor: theme.artLines
                            subtleColor: theme.artLinesSubtle
                            accentColor: theme.accent
                        }

                        RowLayout {
                            Layout.fillWidth: true
                            Layout.topMargin: 8
                            ColumnLayout {
                                Layout.fillWidth: true
                                spacing: 4
                                Text {
                                    Layout.fillWidth: true
                                    text: "Там, где нас нет"
                                    color: theme.text
                                    font.pixelSize: 20
                                    font.bold: true
                                    elide: Text.ElideRight
                                }
                                Text { text: "Молчат Дома"; color: theme.textMuted; font.pixelSize: 13 }
                            }
                            IconButton { iconSource: "icons/heart.svg"; iconColor: theme.icon; iconSize: 23 }
                        }

                        Item {
                            Layout.fillWidth: true
                            Layout.preferredHeight: 20
                            Layout.topMargin: 14
                            Rectangle {
                                anchors.left: parent.left; anchors.right: parent.right; anchors.verticalCenter: parent.verticalCenter
                                height: 3; radius: 1.5; color: theme.progressTrack
                                Rectangle { width: parent.width * 0.34; height: parent.height; radius: 1.5; color: theme.accent }
                            }
                            // The seek bar is a visual placeholder, not a connected control.
                        }
                        RowLayout {
                            Layout.fillWidth: true
                            Text { text: "1:16"; color: theme.textMuted; font.pixelSize: 10 }
                            Item { Layout.fillWidth: true }
                            Text { text: "3:42"; color: theme.textMuted; font.pixelSize: 10 }
                        }
                        RowLayout {
                            Layout.fillWidth: true
                            Layout.topMargin: 8
                            spacing: 0
                            IconButton { iconSource: "icons/shuffle.svg"; iconColor: theme.iconMuted; iconSize: 20 }
                            Item { Layout.fillWidth: true }
                            IconButton { iconSource: "icons/prev.svg"; iconSize: 22 }
                            Item { Layout.fillWidth: true }
                            IconButton {
                                implicitWidth: 50; implicitHeight: 50
                                iconSource: "icons/pause.svg"
                                iconColor: theme.accentForeground; iconSize: 22
                                normalColor: theme.accent
                            }
                            Item { Layout.fillWidth: true }
                            IconButton { iconSource: "icons/next.svg"; iconSize: 22 }
                            Item { Layout.fillWidth: true }
                            IconButton { iconSource: "icons/download.svg"; iconColor: theme.iconMuted; iconSize: 21 }
                        }
                        Item { Layout.fillHeight: true }
                    }
                }
                RowLayout {
                    Layout.fillWidth: true
                    Layout.topMargin: 20
                    Text {
                        text: "БЕЗ АККАУНТА. БЕЗ ЛИШНЕГО."
                        color: theme.textFaint
                        font.pixelSize: 9
                        font.letterSpacing: 1
                        font.weight: Font.DemiBold
                    }
                    Item { Layout.fillWidth: true }
                    Text { text: "✳"; color: theme.accent; font.pixelSize: 18 }
                }
            }
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 78
            color: theme.navBackground
            Rectangle { anchors.top: parent.top; width: parent.width; height: 1; color: theme.border }
            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 14; anchors.rightMargin: 14
                anchors.bottomMargin: 12
                spacing: 0
                NavItem { Layout.fillWidth: true; iconSource: "icons/home.svg"; label: "Главная"; active: true }
                NavItem { Layout.fillWidth: true; iconSource: "icons/compass.svg"; label: "Обзор" }
                NavItem { Layout.fillWidth: true; iconSource: "icons/library.svg"; label: "Библиотека" }
            }
        }
    }
}
