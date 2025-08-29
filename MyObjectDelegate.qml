import QtQuick 2.15

Rectangle {
    width: 200
    height: 60
    color: index % 2 === 0 ? "#eeeeee" : "#cccccc"
    border.color: "#888"

    Text {
        anchors.centerIn: parent
        text: name + " (" + value + ")"
        font.pointSize: 16
    }
}