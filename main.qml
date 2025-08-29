import QtQuick 2.15
import QtQuick.Window 2.15

Window {
    visible: true
    width: 240
    height: 320
    title: "MyObjectModel Example"

    MyObjectView {
        anchors.centerIn: parent
    }
}