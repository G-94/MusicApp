import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import QtQuick.Window 2.15

ApplicationWindow {
    id: window
    width: 1440; height: 900
    minimumWidth: 900; minimumHeight: 650
    visible: true
    title: "NOCTURNE — music for the in-between"
    color: "#0c0d12"

    property color ink: "#f6f4f0"
    property color muted: "#888995"
    property color lime: "#d4fa86"
    property int selectedTrack: 0
    property bool playing: false
    property bool liked: false
    property real progress: 0.34
    property var tracks: [
        { title: "Weightless", artist: "Arlo Parks", album: "Collapsed in Sunbeams", duration: "3:42", colors: ["#e0a879", "#72454c"] },
        { title: "The Less I Know The Better", artist: "Tame Impala", album: "Currents", duration: "3:36", colors: ["#a68ce4", "#4d3c75"] },
        { title: "Pink + White", artist: "Frank Ocean", album: "Blonde", duration: "3:04", colors: ["#d8c8a4", "#6f7c68"] },
        { title: "Show Me How", artist: "Men I Trust", album: "Show Me How", duration: "3:35", colors: ["#a2b6b0", "#4d686b"] }
    ]

    component TextLabel: Text {
        color: window.ink
        font.family: "Inter"
        renderType: Text.NativeRendering
    }
    component Cover: Rectangle {
        id: cover
        property color first: "#d7ae82"
        property color second: "#68515a"
        radius: 8
        clip: true
        gradient: Gradient {
            GradientStop { position: 0; color: cover.first }
            GradientStop { position: 1; color: cover.second }
        }
        Rectangle {
            width: parent.width * 0.72; height: width; radius: width / 2
            x: parent.width * 0.4; y: -height * 0.18
            color: "transparent"; border.color: "#55ffffff"; border.width: 1
        }
        Rectangle {
            width: parent.width * 0.8; height: width; radius: width / 2
            x: -width * 0.35; y: parent.height * 0.48
            color: "#250c0d12"
        }
        Rectangle {
            width: parent.width * 0.45; height: width; radius: width / 2
            anchors.centerIn: parent; color: "#18ffffff"
            border.width: 1; border.color: "#44ffffff"
        }
    }
    component NavItem: Rectangle {
        id: nav
        property string symbol: ""
        property string caption: ""
        property bool active: false
        signal clicked()
        height: 45; radius: 10
        color: active ? "#22252a" : "transparent"
        Row {
            anchors.verticalCenter: parent.verticalCenter; x: 14; spacing: 14
            TextLabel { text: nav.symbol; font.pixelSize: 19; color: nav.active ? window.lime : window.muted; width: 22; horizontalAlignment: Text.AlignHCenter }
            TextLabel { text: nav.caption; font.pixelSize: 13; font.weight: nav.active ? Font.DemiBold : Font.Normal; color: nav.active ? window.ink : window.muted; anchors.verticalCenter: parent.verticalCenter }
        }
        MouseArea { anchors.fill: parent; cursorShape: Qt.PointingHandCursor; onClicked: nav.clicked() }
    }
    component RoundButton: Rectangle {
        id: roundButton
        property string symbol: ""
        property color foreground: window.ink
        property int textSize: 17
        signal clicked()
        width: 38; height: 38; radius: height / 2; color: "transparent"
        TextLabel { anchors.centerIn: parent; text: roundButton.symbol; color: roundButton.foreground; font.pixelSize: roundButton.textSize }
        MouseArea { anchors.fill: parent; cursorShape: Qt.PointingHandCursor; onClicked: roundButton.clicked() }
    }

    RowLayout {
        anchors.fill: parent; spacing: 0
        // Navigation rail
        Rectangle {
            Layout.fillHeight: true; Layout.preferredWidth: 220; color: "#111217"
            Rectangle { anchors.right: parent.right; width: 1; height: parent.height; color: "#24252d" }
            ColumnLayout {
                anchors.fill: parent; anchors.margins: 22; spacing: 0
                Row {
                    Layout.topMargin: 8; Layout.bottomMargin: 44; spacing: 10
                    Rectangle {
                        width: 27; height: 27; radius: 9; color: window.lime
                        Text { anchors.centerIn: parent; text: "✳"; color: "#171d10"; font.pixelSize: 20; font.bold: true }
                    }
                    TextLabel { text: "nocturne"; font.pixelSize: 21; font.bold: true; font.letterSpacing: -1; anchors.verticalCenter: parent.verticalCenter }
                }
                TextLabel { text: "МЕНЮ"; color: "#666873"; font.pixelSize: 10; font.bold: true; font.letterSpacing: 1.5; Layout.leftMargin: 12; Layout.bottomMargin: 12 }
                NavItem { Layout.fillWidth: true; symbol: "⌂"; caption: "Главная"; active: true }
                NavItem { Layout.fillWidth: true; symbol: "⌕"; caption: "Поиск"; onClicked: search.forceActiveFocus() }
                NavItem { Layout.fillWidth: true; symbol: "▦"; caption: "Моя медиатека"; onClicked: listHeading.text = "Моя медиатека" }
                Item { Layout.preferredHeight: 36 }
                RowLayout {
                    Layout.fillWidth: true; Layout.leftMargin: 12; Layout.rightMargin: 8; Layout.bottomMargin: 12
                    TextLabel { text: "МОИ ПЛЕЙЛИСТЫ"; color: "#666873"; font.pixelSize: 10; font.bold: true; font.letterSpacing: 1.2; Layout.fillWidth: true }
                    TextLabel { text: "+"; color: window.muted; font.pixelSize: 20 }
                }
                NavItem { Layout.fillWidth: true; symbol: "♡"; caption: "Любимые треки"; onClicked: listHeading.text = "Любимые треки" }
                NavItem { Layout.fillWidth: true; symbol: "☾"; caption: "После полуночи"; onClicked: listHeading.text = "После полуночи" }
                NavItem { Layout.fillWidth: true; symbol: "☼"; caption: "Медленное утро"; onClicked: listHeading.text = "Медленное утро" }
                Item { Layout.fillHeight: true }
                Rectangle {
                    Layout.fillWidth: true; Layout.preferredHeight: 112; radius: 14; color: "#20251e"
                    Column {
                        anchors.fill: parent; anchors.margins: 14; spacing: 7
                        TextLabel { text: "НАЙДИ СВОЙ РИТМ"; color: window.lime; font.pixelSize: 9; font.bold: true; font.letterSpacing: 1 }
                        TextLabel { text: "Музыка звучит лучше\nвместе."; font.pixelSize: 12; lineHeight: 1.2 }
                        TextLabel { text: "Пригласить друга  ↗"; color: window.lime; font.pixelSize: 11; font.bold: true }
                    }
                }
            }
        }
        // Main area and player
        ColumnLayout {
            Layout.fillWidth: true; Layout.fillHeight: true; spacing: 0
            Flickable {
                id: scroll
                Layout.fillWidth: true; Layout.fillHeight: true
                clip: true; contentWidth: width; contentHeight: content.implicitHeight + 64
                ScrollBar.vertical: ScrollBar { policy: ScrollBar.AsNeeded }
                ColumnLayout {
                    id: content
                    x: 38; y: 28; width: scroll.width - 76; spacing: 0
                    RowLayout {
                        Layout.fillWidth: true; Layout.bottomMargin: 30; spacing: 12
                        Rectangle {
                            Layout.preferredWidth: Math.min(310, scroll.width * 0.32); Layout.preferredHeight: 42
                            radius: 11; color: "#1a1b21"; border.color: "#292a32"
                            RowLayout {
                                anchors.fill: parent; anchors.leftMargin: 14; anchors.rightMargin: 12; spacing: 10
                                TextLabel { text: "⌕"; font.pixelSize: 22; color: "#a1a2ac" }
                                TextField {
                                    id: search
                                    Layout.fillWidth: true; placeholderText: "Артисты, треки, настроение..."
                                    color: window.ink; placeholderTextColor: "#777984"; font.pixelSize: 12
                                    background: Item {}
                                    onAccepted: { listHeading.text = text.length ? "Результаты: " + text : "Сейчас в твоём ритме"; focus = false }
                                }
                            }
                        }
                        Item { Layout.fillWidth: true }
                        TextLabel { text: "ТВОЁ ПРОСТРАНСТВО"; color: "#747680"; font.pixelSize: 10; font.bold: true; font.letterSpacing: 1; visible: scroll.width > 900 }
                        Rectangle { width: 1; height: 25; color: "#30313a"; Layout.leftMargin: 8; Layout.rightMargin: 8; visible: scroll.width > 900 }
                        Rectangle { width: 36; height: 36; radius: 18; color: "#b4a0d7"; Text { anchors.centerIn: parent; text: "A"; color: "#26202d"; font.bold: true; font.pixelSize: 14 } }
                    }
                    // Feature card: drawn entirely with Qt primitives
                    Rectangle {
                        id: hero
                        Layout.fillWidth: true; Layout.preferredHeight: 270; radius: 18; clip: true
                        gradient: Gradient {
                            orientation: Gradient.Horizontal
                            GradientStop { position: 0; color: "#34433a" }
                            GradientStop { position: 0.54; color: "#68775a" }
                            GradientStop { position: 1; color: "#b2bd8d" }
                        }
                        Rectangle { width: 320; height: 320; radius: 160; x: parent.width * 0.68; y: -75; color: "transparent"; border.width: 1; border.color: "#66efffdc" }
                        Rectangle { width: 260; height: 260; radius: 130; x: parent.width * 0.68 + 30; y: -45; color: "transparent"; border.width: 1; border.color: "#55efffdc" }
                        Rectangle { width: 200; height: 200; radius: 100; x: parent.width * 0.68 + 60; y: -15; color: "#25f5ffe8" }
                        Rectangle { width: 145; height: 145; radius: 72; x: parent.width * 0.73; y: 130; color: "#26394231" }
                        TextLabel { x: parent.width * 0.72; y: 85; text: "✳"; color: "#d6edbe"; opacity: 0.75; font.pixelSize: 96 }
                        Column {
                            x: 36; anchors.verticalCenter: parent.verticalCenter; spacing: 11
                            TextLabel { text: "ПЛЕЙЛИСТ ДНЯ  /  01"; font.pixelSize: 10; font.bold: true; font.letterSpacing: 1.8; color: "#dbedca" }
                            TextLabel { text: "На своей\nволне."; font.pixelSize: 42; font.bold: true; font.letterSpacing: -1.8; lineHeight: 0.9 }
                            TextLabel { text: "Немного замедлиться. Почувствовать момент."; color: "#e0e9d7"; font.pixelSize: 12 }
                            Rectangle {
                                width: 142; height: 40; radius: 20; color: window.lime
                                Row { anchors.centerIn: parent; spacing: 9; Text { text: "▶"; color: "#1b2415"; font.pixelSize: 12 }
                                    Text { text: "Слушать"; color: "#1b2415"; font.pixelSize: 12; font.bold: true } }
                                MouseArea { anchors.fill: parent; cursorShape: Qt.PointingHandCursor; onClicked: window.playing = !window.playing }
                            }
                        }
                        TextLabel { anchors.right: parent.right; anchors.bottom: parent.bottom; anchors.margins: 22; text: "CURATED FOR YOU  ✳"; color: "#e3edda"; font.pixelSize: 9; font.letterSpacing: 1.3; font.bold: true }
                    }
                    RowLayout {
                        Layout.fillWidth: true; Layout.topMargin: 32; Layout.bottomMargin: 17
                        Column { spacing: 5
                            TextLabel { id: listHeading; text: "Сейчас в твоём ритме"; font.pixelSize: 21; font.bold: true; font.letterSpacing: -0.5 }
                            TextLabel { text: "Знакомые звуки и новые открытия"; color: window.muted; font.pixelSize: 12 }
                        }
                        Item { Layout.fillWidth: true }
                        TextLabel { text: "ВСЕ ТРЕКИ  ↗"; color: window.lime; font.pixelSize: 10; font.bold: true; font.letterSpacing: 0.8 }
                    }
                    RowLayout {
                        Layout.fillWidth: true; Layout.bottomMargin: 8
                        TextLabel { text: "#"; color: "#656773"; font.pixelSize: 10; Layout.preferredWidth: 30; horizontalAlignment: Text.AlignHCenter }
                        TextLabel { text: "НАЗВАНИЕ"; color: "#656773"; font.pixelSize: 10; font.letterSpacing: 1; Layout.fillWidth: true }
                        TextLabel { text: "АЛЬБОМ"; color: "#656773"; font.pixelSize: 10; font.letterSpacing: 1; Layout.preferredWidth: 190; visible: scroll.width > 850 }
                        TextLabel { text: "◷"; color: "#656773"; font.pixelSize: 15; Layout.preferredWidth: 50 }
                    }
                    Rectangle { Layout.fillWidth: true; Layout.preferredHeight: 1; color: "#272830" }
                    Repeater {
                        model: window.tracks
                        delegate: Rectangle {
                            required property int index
                            required property var modelData
                            Layout.fillWidth: true; Layout.preferredHeight: 60; radius: 8
                            color: trackMouse.containsMouse ? "#1b1c23" : "transparent"
                            RowLayout {
                                anchors.fill: parent; spacing: 10
                                TextLabel { text: window.selectedTrack === index && window.playing ? "♪" : (index + 1 < 10 ? "0" : "") + (index + 1); color: window.selectedTrack === index ? window.lime : "#70727d"; font.pixelSize: 11; Layout.preferredWidth: 30; horizontalAlignment: Text.AlignHCenter }
                                Cover { Layout.preferredWidth: 40; Layout.preferredHeight: 40; first: modelData.colors[0]; second: modelData.colors[1]; radius: 6 }
                                Column { Layout.fillWidth: true; spacing: 4
                                    TextLabel { text: modelData.title; font.pixelSize: 12; font.bold: true; color: window.selectedTrack === index ? window.lime : window.ink }
                                    TextLabel { text: modelData.artist; font.pixelSize: 11; color: window.muted }
                                }
                                TextLabel { text: modelData.album; font.pixelSize: 11; color: window.muted; Layout.preferredWidth: 190; visible: scroll.width > 850; elide: Text.ElideRight }
                                TextLabel { text: modelData.duration; font.pixelSize: 11; color: window.muted; Layout.preferredWidth: 50 }
                            }
                            MouseArea { id: trackMouse; anchors.fill: parent; hoverEnabled: true; cursorShape: Qt.PointingHandCursor; onClicked: { window.selectedTrack = index; window.playing = true; window.progress = 0 } }
                        }
                    }
                    RowLayout {
                        Layout.fillWidth: true; Layout.topMargin: 20
                        TextLabel { text: "СДЕЛАНО ДЛЯ ТЕБЯ"; color: "#686a76"; font.pixelSize: 10; font.bold: true; font.letterSpacing: 1.4 }
                        Item { Layout.fillWidth: true }
                        TextLabel { text: "МУЗЫКА БЕЗ ЛИШНИХ СЛОВ  ✳"; color: "#686a76"; font.pixelSize: 9; font.letterSpacing: 1 }
                    }
                }
            }
            // Persistent player
            Rectangle {
                Layout.fillWidth: true; Layout.preferredHeight: 96; color: "#17181e"
                Rectangle { width: parent.width; height: 1; color: "#2b2c34" }
                RowLayout {
                    anchors.fill: parent; anchors.leftMargin: 30; anchors.rightMargin: 30; spacing: 12
                    Cover { Layout.preferredWidth: 53; Layout.preferredHeight: 53; first: window.tracks[window.selectedTrack].colors[0]; second: window.tracks[window.selectedTrack].colors[1] }
                    Column {
                        Layout.preferredWidth: 145; spacing: 5
                        TextLabel { width: parent.width; text: window.tracks[window.selectedTrack].title; font.pixelSize: 12; font.bold: true; elide: Text.ElideRight }
                        TextLabel { text: window.tracks[window.selectedTrack].artist; font.pixelSize: 11; color: window.muted }
                    }
                    RoundButton { symbol: window.liked ? "♥" : "♡"; foreground: window.liked ? window.lime : window.muted; onClicked: window.liked = !window.liked }
                    Item { Layout.fillWidth: true }
                    ColumnLayout {
                        Layout.preferredWidth: Math.min(420, window.width * 0.3); spacing: 3
                        RowLayout {
                            Layout.alignment: Qt.AlignHCenter; spacing: 9
                            RoundButton { symbol: "⤨"; foreground: window.muted; textSize: 15 }
                            RoundButton { symbol: "⏮"; textSize: 15; onClicked: { window.selectedTrack = (window.selectedTrack + window.tracks.length - 1) % window.tracks.length; window.progress = 0 } }
                            RoundButton { symbol: window.playing ? "Ⅱ" : "▶"; color: window.ink; foreground: "#17181e"; textSize: 15; onClicked: window.playing = !window.playing }
                            RoundButton { symbol: "⏭"; textSize: 15; onClicked: { window.selectedTrack = (window.selectedTrack + 1) % window.tracks.length; window.progress = 0 } }
                            RoundButton { symbol: "↻"; foreground: window.muted; textSize: 18 }
                        }
                        RowLayout {
                            Layout.fillWidth: true; spacing: 7
                            TextLabel { text: "1:16"; color: window.muted; font.pixelSize: 9 }
                            Slider {
                                id: seek; Layout.fillWidth: true; Layout.preferredHeight: 14; from: 0; to: 1; value: window.progress
                                onMoved: window.progress = value
                                background: Rectangle { x: seek.leftPadding; y: seek.topPadding + seek.availableHeight / 2 - 2; width: seek.availableWidth; height: 3; radius: 2; color: "#464750"; Rectangle { width: seek.visualPosition * parent.width; height: parent.height; radius: 2; color: window.lime } }
                                handle: Rectangle { x: seek.leftPadding + seek.visualPosition * (seek.availableWidth - width); y: seek.topPadding + seek.availableHeight / 2 - height / 2; width: 8; height: 8; radius: 4; color: window.lime }
                            }
                            TextLabel { text: window.tracks[window.selectedTrack].duration; color: window.muted; font.pixelSize: 9 }
                        }
                    }
                    Item { Layout.fillWidth: true }
                    TextLabel { text: "♬"; color: window.muted; font.pixelSize: 18; visible: window.width > 1100 }
                    TextLabel { text: "◖))"; color: window.muted; font.pixelSize: 14; Layout.leftMargin: 12; visible: window.width > 1100 }
                    Rectangle { Layout.preferredWidth: 70; Layout.preferredHeight: 3; radius: 2; color: "#45464e"; visible: window.width > 1100; Rectangle { width: parent.width * 0.7; height: parent.height; radius: 2; color: "#d3d4d2" } }
                }
            }
        }
    }
}
