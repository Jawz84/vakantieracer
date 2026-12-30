// The volume of the lines of the sound card, such as the CD player. Original file:
// C:\libraries\dxdraw\Mixer.cpp. 0x0049b510 lies between Msg.cpp and it. The names are ours.
#include <string.h>
#include <windows.h>

#include <mmsystem.h>

#include "initlib.h"

#define SOURCE "C:\\libraries\\dxdraw\\Mixer.cpp"

const int ERROR_MIXER = 10000;

enum Control
{
    CONTROL_VOLUME,
    CONTROL_TREBLE,
    CONTROL_BASS,
    CONTROL_COUNT
};

// GLOBAL: SPEL 0x0050dc68
DWORD g_controlTypes[CONTROL_COUNT] = {MIXERCONTROL_CONTROLTYPE_VOLUME, MIXERCONTROL_CONTROLTYPE_TREBLE,
                                       MIXERCONTROL_CONTROLTYPE_BASS};

// GLOBAL: SPEL 0x00590990
MIXERCONTROLDETAILS_UNSIGNED g_controlValue = {0};

// GLOBAL: SPEL 0x00590998
MIXERCONTROLDETAILS g_controlDetails = {0};

// GLOBAL: SPEL 0x005909b0
MIXERCONTROL g_control = {0};

// GLOBAL: SPEL 0x00590a48
MIXERLINECONTROLS g_lineControls = {0};

// GLOBAL: SPEL 0x00590a60
MIXERLINE g_mixerLine = {0};

// GLOBAL: SPEL 0x00590b08
HMIXER g_mixer = 0;

// GLOBAL: SPEL 0x00590b0c
int g_mixerIsOpen = 0;

// FUNCTION: SPEL 0x0049b510
const char* GetMixerError(int error)
{
    switch (error)
    {
    case MMSYSERR_NODRIVER:
        return "no driver available for this mixer device";
    case MMSYSERR_INVALHANDLE:
        return "invalid mixer object handle";
    case MMSYSERR_BADDEVICEID:
        return "invalid mixer devive id (mixerobj)";
    case MMSYSERR_INVALFLAG:
        return "one or more flags are invalid";
    case MMSYSERR_INVALPARAM:
        return "one or more parameters are invalid";
    case MIXERR_INVALLINE:
        return "invalid audio line";
    case MIXERR_INVALCONTROL:
        return "the control reference is invalid";
    default:
        return "unknown error or warning by Win95";
    }
}

// Finds the first device with this line and control. Returns 0 when there is none.
// FUNCTION: SPEL 0x0049b570
int OpenMixer(int device, int control)
{
    if (control < 0 || control >= CONTROL_COUNT)
        FatalError(" %s(%d) : control type out of bounds error (%d)\n", SOURCE, 95, control);
    UINT deviceCount = mixerGetNumDevs();
    if (deviceCount > 0)
    {
        for (UINT i = 0; i < deviceCount; i++)
        {
            MMRESULT result = mixerOpen(&g_mixer, i, 0, 0, 0);
            if (result == MMSYSERR_NOERROR)
            {
                memset(&g_mixerLine, 0, sizeof(g_mixerLine));
                g_mixerLine.cbStruct = sizeof(g_mixerLine);
                g_mixerLine.dwComponentType = device;
                result = mixerGetLineInfo((HMIXEROBJ)g_mixer, &g_mixerLine, MIXER_GETLINEINFOF_COMPONENTTYPE);
                if (result == MMSYSERR_NOERROR)
                {
                    memset(&g_lineControls, 0, sizeof(g_lineControls));
                    memset(&g_control, 0, sizeof(g_control));
                    g_lineControls.cbStruct = sizeof(g_lineControls);
                    g_lineControls.dwLineID = g_mixerLine.dwLineID;
                    g_lineControls.dwControlType = g_controlTypes[control];
                    g_lineControls.cControls = 1;
                    g_lineControls.cbmxctrl = sizeof(g_control);
                    g_lineControls.pamxctrl = &g_control;
                    result = mixerGetLineControls((HMIXEROBJ)g_mixer, &g_lineControls,
                                                  MIXER_GETLINECONTROLSF_ONEBYTYPE);
                    if (result == MMSYSERR_NOERROR)
                    {
                        memset(&g_controlDetails, 0, sizeof(g_controlDetails));
                        memset(&g_controlValue, 0, sizeof(g_controlValue));
                        g_controlDetails.cbStruct = sizeof(g_controlDetails);
                        g_controlDetails.dwControlID = g_control.dwControlID;
                        g_controlDetails.cChannels = 1;
                        g_controlDetails.cbDetails = sizeof(g_controlValue);
                        g_controlDetails.paDetails = &g_controlValue;
                        result = mixerGetControlDetails((HMIXEROBJ)g_mixer, &g_controlDetails, 0);
                        if (result == MMSYSERR_NOERROR)
                        {
                            g_mixerIsOpen = 1;
                            return 1;
                        }
                        FatalError(" %s(%d) : error get mixer control details (%s)\n", SOURCE, 136,
                                   GetMixerError(result));
                    }
                }
                else
                    Log(" %s(%d) : error geting line info (%s)\n", SOURCE, 140, GetMixerError(result));
                mixerClose(g_mixer);
                g_mixer = 0;
            }
            else
                FatalError(" %s(%d) : error opening mixer device (%s)\n", SOURCE, 145, GetMixerError(result));
        }
    }
    return 0;
}

// FUNCTION: SPEL 0x0049b790
void CloseMixer()
{
    if (g_mixerIsOpen)
    {
        if (g_mixer)
        {
            mixerClose(g_mixer);
            g_mixer = 0;
        }
        g_mixerIsOpen = 0;
    }
}

// FUNCTION: SPEL 0x0049b7c0
int GetMixerValue()
{
    if (g_mixerIsOpen)
    {
        mixerGetControlDetails((HMIXEROBJ)g_mixer, &g_controlDetails, 0);
        return g_controlValue.dwValue;
    }
    return -1;
}

// FUNCTION: SPEL 0x0049b7f0
void SetMixerValue(int volume)
{
    if (g_mixerIsOpen)
    {
        g_controlValue.dwValue = volume;
        mixerSetControlDetails((HMIXEROBJ)g_mixer, &g_controlDetails, 0);
    }
}

// FUNCTION: SPEL 0x0049b820
int SetLineVolume(int device, int volume)
{
    switch (device)
    {
    case MIXERLINE_COMPONENTTYPE_DST_SPEAKERS:
    case MIXERLINE_COMPONENTTYPE_DST_WAVEIN:
    case MIXERLINE_COMPONENTTYPE_DST_VOICEIN:
    case MIXERLINE_COMPONENTTYPE_SRC_LINE:
    case MIXERLINE_COMPONENTTYPE_SRC_MICROPHONE:
    case MIXERLINE_COMPONENTTYPE_SRC_SYNTHESIZER:
    case MIXERLINE_COMPONENTTYPE_SRC_COMPACTDISC:
    case MIXERLINE_COMPONENTTYPE_SRC_WAVEOUT:
        break;
    default:
        FatalError(" %s(%d) : unknown device selected %d", SOURCE, 205, device);
        break;
    }
    if (!OpenMixer(device, CONTROL_VOLUME))
        return ERROR_MIXER;
    if (volume < g_control.Bounds.lMinimum || volume > g_control.Bounds.lMaximum)
        FatalError(" %s(%d) : error setting volume value out of bounds %d [%d..%d]\n", SOURCE, 213, volume,
                   g_control.Bounds.lMinimum, g_control.Bounds.lMaximum);
    SetMixerValue(volume);
    CloseMixer();
    return 0;
}

// FUNCTION: SPEL 0x0049b8c0
int GetLineVolume(int device)
{
    switch (device)
    {
    case MIXERLINE_COMPONENTTYPE_DST_SPEAKERS:
    case MIXERLINE_COMPONENTTYPE_DST_WAVEIN:
    case MIXERLINE_COMPONENTTYPE_DST_VOICEIN:
    case MIXERLINE_COMPONENTTYPE_SRC_LINE:
    case MIXERLINE_COMPONENTTYPE_SRC_MICROPHONE:
    case MIXERLINE_COMPONENTTYPE_SRC_SYNTHESIZER:
    case MIXERLINE_COMPONENTTYPE_SRC_COMPACTDISC:
    case MIXERLINE_COMPONENTTYPE_SRC_WAVEOUT:
        break;
    default:
        FatalError(" %s(%d) : unknown device selected %d", SOURCE, 238, device);
        break;
    }
    if (!OpenMixer(device, CONTROL_VOLUME))
        return -1;
    int volume = GetMixerValue();
    CloseMixer();
    return volume;
}
