UnderpassRuins_AnorithCradily_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, UnderpassRuins_AnorithCradily_OnTransition
    .byte 0

@ VAR_TEMP_0: 0 = uninitialized, 1 = Cradily (warp 0), 2 = Anorith (warp 1).
@ Each object has its own temporary flag for independent removal.
UnderpassRuins_AnorithCradily_OnTransition:
    goto_if_ne VAR_TEMP_0, 0, UnderpassRuins_AnorithCradily_OnTransitionEnd
    call UnderpassRuins_AnorithCradily_HideAllObjects
    specialvar VAR_RESULT, GetCurrentMapWarpId
    goto_if_eq VAR_RESULT, 0, UnderpassRuins_AnorithCradily_EnterCradily
    goto_if_eq VAR_RESULT, 1, UnderpassRuins_AnorithCradily_EnterAnorith
    end

UnderpassRuins_AnorithCradily_EnterAnorith:
    setvar VAR_TEMP_0, 2
    clearflag FLAG_TEMP_1 @ (12, 5)
    clearflag FLAG_TEMP_2 @ (12, 3)
    clearflag FLAG_TEMP_3 @ (28, 27)
    clearflag FLAG_TEMP_4 @ (28, 25)
    clearflag FLAG_TEMP_5 @ (67, 27)
    clearflag FLAG_TEMP_6 @ (67, 25)
    clearflag FLAG_TEMP_7 @ (60, 35)
    end

UnderpassRuins_AnorithCradily_EnterCradily:
    setvar VAR_TEMP_0, 1
    clearflag FLAG_TEMP_8 @ (9, 39)
    clearflag FLAG_TEMP_9 @ (40, 33)
    clearflag FLAG_TEMP_A @ (75, 49)
    clearflag FLAG_TEMP_B @ (61, 58)
    end

UnderpassRuins_AnorithCradily_HideAllObjects:
    setflag FLAG_TEMP_1 @ (12, 5)
    setflag FLAG_TEMP_2 @ (12, 3)
    setflag FLAG_TEMP_3 @ (28, 27)
    setflag FLAG_TEMP_4 @ (28, 25)
    setflag FLAG_TEMP_5 @ (67, 27)
    setflag FLAG_TEMP_6 @ (67, 25)
    setflag FLAG_TEMP_7 @ (60, 35)
    setflag FLAG_TEMP_8 @ (9, 39)
    setflag FLAG_TEMP_9 @ (40, 33)
    setflag FLAG_TEMP_A @ (75, 49)
    setflag FLAG_TEMP_B @ (61, 58)
    setflag FLAG_TEMP_C @ (40, 15)
    setflag FLAG_TEMP_D @ (40, 6)
    setflag FLAG_TEMP_F @ (71, 4)
    return

UnderpassRuins_AnorithCradily_OnTransitionEnd:
    end
