/****************************************************************************
 *
 * (c) 2009-2020 QGROUNDCONTROL PROJECT <http://www.qgroundcontrol.org>
 *
 * QGroundControl is licensed according to the terms in the file
 * COPYING.md in the root of the source code directory.
 *
 ****************************************************************************/

import QtQml.Models 2.12

import QGroundControl           1.0
import QGroundControl.Controls  1.0

ToolStripActionList {
    id: _root

    signal displayPreFlightChecklist

    model: [
        ToolStripAction {
            text:           qsTr("Plan")
            iconSource:     "/qmlimages/Plan.svg"
            onTriggered:    mainWindow.showPlanView()
        },
        PreFlightCheckListShowAction { onTriggered: displayPreFlightChecklist() },
        GuidedActionTakeoff { },
        GuidedActionLand { },
        GuidedActionRTL { },
        GuidedActionPause { },
        GuidedActionActionList { },
        GuidedActionGripper { },
        // AERONEXT: ArduPilot の散布装置（AC_Sprayer）を MAV_CMD_DO_SPRAYER でオン／オフする
        ToolStripAction {
            id:         sprayerAction

            // ArduPilot は散布状態をテレメトリで返さないため、送信したコマンドの状態を保持する
            property var  _vehicle:     QGroundControl.multiVehicleManager.activeVehicle
            property bool _sprayOn:     false
            readonly property int _mavCmdDoSprayer:  216    // MAV_CMD_DO_SPRAYER (ardupilotmega)
            readonly property int _compIdAutopilot:  1      // MAV_COMP_ID_AUTOPILOT1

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
