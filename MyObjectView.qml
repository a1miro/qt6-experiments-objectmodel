import QtQuick 2.15

ListView {
    width: 220
    height: 300
    model: myObjectModel
    delegate: MyObjectDelegate {}
}