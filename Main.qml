import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts

ApplicationWindow {
    width: 1120
    height: 630
    visible: true
    title: qsTr("Kotor Lightsaber Customizer")

    // set font color to 41b3df
    FontLoader {
        id: oldrepublicfont
        source: "fonts/Old_R.ttf"
    }

    font.pixelSize: 8
    font.family: oldrepublicfont.font.family
    font.weight: oldrepublicfont.font.weight

    DataModels {id: models}

    component BlueLabel: Label{
        color: "#41b3df"
    }

    // TODO: Adjust for different window/parent sizes
    Pane {
        anchors.left: parent.left
        height:parent.height
        width: parent.width*.8
        background: Rectangle{color: "#00011a"
        border.color: "#41b3df"}

        RowLayout {
            id: nameRow
            anchors.top: parent.top
            width: 100
            anchors.horizontalCenter: parent.horizontalCenter

            BlueLabel {
                anchors.right: nameInput.left
                text: qsTr("Build Name: ")
            }
            TextField {
                id: nameInput
                anchors.left: parent.horizontalCenter
                color: "#41b3df"
                Layout.bottomMargin: 10
                background: Rectangle {
                    implicitWidth: 150
                    color: "#00011a"
                    border.color: "#41b3df"
                }
            }
        }

        RowLayout{
            id: attrTable
            anchors.top: nameRow.bottom
            width: parent.width
            spacing: 10

            component AttrTextField: TextField {
                Layout.fillWidth: true
                color: "#41b3df"
                horizontalAlignment: TextInput.AlignHCenter
                inputMethodHints: Qt.ImhDigitsOnly
                background: Rectangle {
                    implicitWidth: 60
                    color: "#00011a"
                    border.color: "#41b3df"
                }
                text: "8"
                maximumLength: 2
            }

            BlueLabel{
                text: qsTr("Str")
                Layout.fillWidth: true
            }

            AttrTextField{
                id: strAtt
                onEditingFinished: beLS.setStr(strAtt.text)
            }

            BlueLabel{
                text: qsTr("Con")
                Layout.fillWidth: true
            }

            AttrTextField {
                id: conAtt
                onEditingFinished: beLS.setCon(conAtt.text)
            }
            BlueLabel{
                text: qsTr("Dex")
                Layout.fillWidth: true
            }

            AttrTextField {
                id: dexAtt
                onEditingFinished: beLS.setDex(dexAtt.text)
            }

            BlueLabel{
                text: qsTr("Int")
                Layout.fillWidth: true
            }

            AttrTextField {
                id: intAtt
                onEditingFinished: beLS.setInt(intAtt.text)
            }
            BlueLabel{
                text: qsTr("Wis")
                Layout.fillWidth: true
            }

            AttrTextField {
                id: wisAtt
                onEditingFinished: beLS.setWis(wisAtt.text)
            }
            BlueLabel{
                text: qsTr("Char")
                Layout.fillWidth: true
            }

            AttrTextField {
                id: charAtt
                onEditingFinished: beLS.setChar(charAtt.text)
            }
        }

        GridLayout{
            anchors.bottom: selectControls.top
            anchors.bottomMargin: 25
            anchors.horizontalCenter: parent.horizontalCenter
            columns: 6
            rows: 2

            component UpgradeCombo: ComboBox {
                model: models.upgradeModel
                textRole: "deviceText"
                valueRole: "val"

                Image{
                    width:  25
                    anchors.verticalCenter: parent.verticalCenter
                    x: 75
                    fillMode: Image.PreserveAspectFit
                    source: "crystals/" + parent.currentText + "_crys.png"
                }
            }

            component ColorCombo: ComboBox {
                model: models.colorModel

                Image{
                    width:  25
                    anchors.verticalCenter: parent.verticalCenter
                    x: 75
                    fillMode: Image.PreserveAspectFit
                    source: "crystals/" + parent.currentText + "_crys.png"
                }
            }

            ComboBox {
                id: lightsaberSel
                Layout.row: 0
                Layout.column: 1
                model: dualSwitch.checked ? models.saberModelDual : models.saberModel
                popup.y: -popup.height
                textRole: "deviceText"
                valueRole: "val"
                onActivated: {
                    beLS.setSaber(this.currentValue)
                }
            }

            UpgradeCombo {
                id: upgradeCrys1Combo
                Layout.row: 1
                Layout.column: 0
                onActivated: {
                    beLS.setUpgrade1(this.currentValue)
                }
            }

            ColorCombo {
                id: colorCrysCombo
                Layout.row: 1
                Layout.column: 1
                textRole: "deviceText"

                valueRole: "val"
                onActivated: {console.log(colorCrysCombo.currentValue)
                    beLS.setColor(colorCrysCombo.currentValue)
                }
            }

            UpgradeCombo {
                id: upgradeCrys2Combo
                Layout.row: 1
                Layout.column: 2
                x: 375
                onActivated: {
                    beLS.setUpgrade2(this.currentValue)
                }
            }

            ComboBox {
                id: lightsaber2Sel
                Layout.row: 0
                Layout.column: 4
                model: models.saberModelDual
                textRole: "deviceText"
                visible: dualSwitch.checked
                popup.y: -popup.height
                valueRole: "val"
                onActivated: {
                    beLS.setSaber2(this.currentValue)
                }
            }

            UpgradeCombo {
                id: saber2Up1Combo
                Layout.row: 1
                Layout.column: 3
                visible: dualSwitch.checked
                onActivated: {
                    beLS.setS2Upgrade1(this.currentValue)
                }
            }

            ColorCombo {
                id: colorCrys2Combo
                Layout.row: 1
                Layout.column: 4
                textRole: "deviceText"
                visible: dualSwitch.checked
                valueRole: "val"
                onActivated: {console.log(colorCrys2Combo.currentValue)
                    beLS.setColor2(this.currentValue)
                }
            }

            UpgradeCombo {
                id: saber2Up2Combo
                Layout.row: 1
                Layout.column: 5
                visible: dualSwitch.checked
                onActivated: {
                    beLS.setS2Upgrade2(this.currentValue)
                }
            }
        }

        RowLayout {
            id: selectControls
            anchors.bottom: parent.bottom
            anchors.horizontalCenter: parent.horizontalCenter
            spacing:5

            Label{
                text: qsTr("Dual Wield")
            }

            Switch{
                id: dualSwitch
                onCheckedChanged: {
                    if(dualSwitch.checked){
                        lightsaberSel.currentValue = 0
                        beLS.setSaber(0)
                    }
                }
            }

            Button {
                id: crysDetails
                text: qsTr("Show Crystal Details")
                // x: 75
                // y: 200
            }

            Button {
                id: saveButton
                text: qsTr("Save")
                onPressed:{
                    beSM.saveConfig(nameInput.text, dualSwitch.checked)
                }
            }

            Button {
                id: loadButton
                text: qsTr("Load")
                onPressed:{

                    saveSelect.open()
                }
            }

            Button {
                id: deleteButton
                text: qsTr("Delete")
            }
        }

        Popup {
            id: saveSelect
            x: (parent.width - width) / 2
            y: (parent.height - height) / 2
            width: 250
            height: 300
            modal: true
            focus: true
            closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside

            background: Rectangle {
                color: "#00011a"
                border.color: "#41b3df"
            }

            ColumnLayout {
                BlueLabel{
                    text: qsTr("Select Save")
                }

                ComboBox {
                    id: saveSelCombo
                    model: beSM.save_names
                    textRole: "deviceText"
                    valueRole: "val"

                }

                Button {
                    id: submitSave
                    text: qsTr("Submit")
                }

            }

        }

    }

    Pane {
        anchors.right: parent.right
        height: parent.height
        width: parent.width*.2
        background: Rectangle{color: "#00011a"
        border.color: "#41b3df"}

        Text {
            text: {
                qsTr("")
            }
        }
    }
}
