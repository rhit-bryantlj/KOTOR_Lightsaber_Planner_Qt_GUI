import QtQuick

Item {

    property alias upgradeModel: upgradeModel
    property alias saberModel: saberModel
    property alias saberModelDual: saberModelDual
    property alias colorModel: colorModel

    ListModel {
        id: saberModel

        ListElement {
            deviceText: "Single Blade"
            val: 0
        }
        ListElement {
            deviceText: "Double Blade"
            val: 1
        }
        ListElement {
            deviceText: "Short Lightsaber"
            val: 2
        }
    }

    ListModel {
        id: saberModelDual

        ListElement {
            deviceText: "Single Blade"
            val: 0
        }
        ListElement {
            deviceText: "Short Lightsaber"
            val: 2
        }
    }

    ListModel {
        id: colorModel

        ListElement {
            deviceText: "Blue"
            val: 0
        }
        ListElement {
            deviceText: "Green"
            val: 1
        }
        ListElement {
            deviceText: "Red"
            val: 2
        }
        ListElement {
            deviceText: "Yellow"
            val: 3
        }
        ListElement {
            deviceText: "Violet"
            val: 4
        }
        ListElement {
            deviceText: "Heart of Guardian"
            val: 5
        }
        ListElement {
            deviceText: "Mantle of Force"
            val: 6
        }
    }

    ListModel {
        id: upgradeModel

        ListElement {
            deviceText: "None"
            val: 0
        }
        ListElement {
            deviceText: "Rubat"
            val: 1
        }
        ListElement {
            deviceText: "Damind"
            val: 2
        }
        ListElement {
            deviceText: "Eralam"
            val: 3
        }
        ListElement {
            deviceText: "Sapith"
            val: 4
        }
        ListElement {
            deviceText: "Nextor"
            val: 5
        }
        ListElement {
            deviceText: "Opila"
            val: 6
        }
        ListElement {
            deviceText: "Jenruax"
            val: 7
        }
        ListElement {
            deviceText: "Phond"
            val: 8
        }
        ListElement {
            deviceText: "Luxum"
            val: 9
        }
        ListElement {
            deviceText: "Firkrann"
            val: 10
        }
        ListElement {
            deviceText: "Bondar"
            val: 11
        }
        ListElement {
            deviceText: "Sigil"
            val: 12
        }
        ListElement {
            deviceText: "Upari"
            val: 13
        }
        ListElement {
            deviceText: "Solari"
            val: 14
        }
        ListElement {
            deviceText: "Krayt"
            val: 15
        }
    }
}
