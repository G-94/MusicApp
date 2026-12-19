import QtQuick

// Independent decorative layer. No album/artist/track image is used.
Item {
    id: root
    property color lineColor
    property color subtleColor
    property color accentColor

    Repeater {
        model: 3
        Rectangle {
            required property int index
            anchors.centerIn: parent
            width: parent.width * (0.94 - index * 0.22)
            height: width
            radius: width / 2
            color: "transparent"
            border.width: 1
            border.color: index === 1 ? root.lineColor : root.subtleColor
        }
    }
    Rectangle { anchors.centerIn: parent; width: parent.width; height: 1; color: root.subtleColor; opacity: 0.5 }
    Rectangle { anchors.centerIn: parent; width: 1; height: parent.height; color: root.subtleColor; opacity: 0.5 }
    Rectangle {
        anchors.centerIn: parent
        width: 44; height: 44; radius: 22
        color: "transparent"
        border.width: 1; border.color: root.accentColor
        Icon { anchors.centerIn: parent; width: 22; height: 22; source: "icons/wave.svg"; tint: root.accentColor }
    }
}
