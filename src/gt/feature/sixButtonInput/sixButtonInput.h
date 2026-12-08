// This module provides an alternative to the standard update_inputs() function.
// If ENABLE_MODULE_SIXBUTTONINPUT is active, use update_six_button_inputs()
// to capture extended Genesis 6-button controller inputs.

#ifndef SIXBUTTONINPUT_H
#define SIXBUTTONINPUT_H

#include "../../input.h"
#include "../../../gen/modules_enabled.h"

#ifndef ENABLE_MODULE_SIXBUTTONINPUT
#error "Module SIXBUTTONINPUT included but not enabled!"
#endif

#ifdef ENABLE_MODULE_SIXBUTTONINPUT

#define INPUT_MASK_SIX_BUTTON_UP       2048
#define INPUT_MASK_SIX_BUTTON_DOWN     1024
#define INPUT_MASK_SIX_BUTTON_LEFT     512
#define INPUT_MASK_SIX_BUTTON_RIGHT    256
#define INPUT_MASK_SIX_BUTTON_A        16
#define INPUT_MASK_SIX_BUTTON_B        4096
#define INPUT_MASK_SIX_BUTTON_C        8192
#define INPUT_MASK_SIX_BUTTON_START    32
#define INPUT_MASK_SIX_BUTTON_MODE     1
#define INPUT_MASK_SIX_BUTTON_X        2
#define INPUT_MASK_SIX_BUTTON_Y        4
#define INPUT_MASK_SIX_BUTTON_Z        8

#define INPUT_MASK_SIX_BUTTON_ALL_KEYS \
    (INPUT_MASK_SIX_BUTTON_UP | INPUT_MASK_SIX_BUTTON_DOWN | \
     INPUT_MASK_SIX_BUTTON_LEFT | INPUT_MASK_SIX_BUTTON_RIGHT | \
     INPUT_MASK_SIX_BUTTON_A | INPUT_MASK_SIX_BUTTON_B | \
     INPUT_MASK_SIX_BUTTON_C | INPUT_MASK_SIX_BUTTON_START | \
     INPUT_MASK_SIX_BUTTON_MODE | INPUT_MASK_SIX_BUTTON_X | \
     INPUT_MASK_SIX_BUTTON_Y | INPUT_MASK_SIX_BUTTON_Z)

extern unsigned char six_button_p1_enabled;
extern unsigned char six_button_p2_enabled;

/* Runs handshake detection on both ports and enables/disables extra 4 buttons */
void handshake_six_button_inputs(void);

/* Manual override helpers if you want to force-enable or disable extra buttons */
void set_six_button_p1_enabled(unsigned char enabled);
void set_six_button_p2_enabled(unsigned char enabled);

void update_six_button_inputs(void);

#endif // ENABLE_MODULE_SIXBUTTONINPUT
#endif // SIXBUTTONINPUT_H