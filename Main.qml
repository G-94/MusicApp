import QtQuick
import QtQuick.Controls

ApplicationWindow {
    visible: true
    width: 400
    height: 600
    title: "MusicApp"

    Column {
        anchors.centerIn: parent
        spacing: 12

        Text { text: "MusicApp"; font.pixelSize: 24 }
        Button {
            text: "Play"
            onClicked: playerService.play()
        }
        Button {
            text: "Next"
            onClicked: playerService.nextSong()
        }
    }
}