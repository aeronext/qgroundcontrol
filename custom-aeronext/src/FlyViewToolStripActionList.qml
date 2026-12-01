import QtQml.Models

import QGroundControl
import QGroundControl.Controls
import QGroundControl.FlyView

ToolStripActionList {
    id: _root

    model: [
        GuidedActionTakeoff { },
        GuidedActionLand { },
        GuidedActionRTL { },
        GuidedActionPause { },
        FlyViewAdditionalActionsButton { },
        GuidedToolStripAction {
            text:       _guidedController._customController.customButtonTitle
            iconSource: "/res/gear-white.svg"
            visible:    true
            enabled:    true
            actionID:   _guidedController._customController.actionCustomButton
        },
        // AERONEXT: ArduPilot の散布装置（AC_Sprayer）を MAV_CMD_DO_SPRAYER でオン／オフする
        ToolStripAction {
            id:         sprayerAction

            // ArduPilot は散布状態をテレメトリで返さないため、送信したコマンドの状態を保持する
            property var  _vehicle:     QGroundControl.multiVehicleManager.activeVehicle
            property bool _sprayOn:     false
            readonly property int _mavCmdDoSprayer: 216     // MAV_CMD_DO_SPRAYER (ardupilotmega)
            readonly property int _compIdAutopilot: 1       // MAV_COMP_ID_AUTOPILOT1

            text:       _sprayOn ? qsTr("散布停止") : qsTr("散布開始")
            iconSource: "/custom/img/sprayer.svg"
            visible:    _vehicle ? _vehicle.apmFirmware : false
            enabled:    _vehicle ? !_vehicle.vehicleLinkManager.communicationLost : false

            on_VehicleChanged: _sprayOn = false

            onTriggered: {
                if (!_vehicle) {
                    return
                }
                var newState = !_sprayOn
                _vehicle.sendCommand(_compIdAutopilot, _mavCmdDoSprayer, true /* showError */, newState ? 1 : 0)
                _sprayOn = newState
            }
        }
    ]
}
