import QtQuick
import QtQuick.Effects

// SVG files are separate assets; MultiEffect applies a theme color to each one.
Image {
    id: root
    property color tint
    fillMode: Image.PreserveAspectFit
    sourceSize.width: Math.max(1, width * 2)
    sourceSize.height: Math.max(1, height * 2)
    layer.enabled: true
    layer.effect: MultiEffect {
        colorization: 1.0
        colorizationColor: root.tint
    }
}
