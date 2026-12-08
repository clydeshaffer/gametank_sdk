#include "../../input.h"
#include "sixButtonInput.h"
#include "../../../gen/modules_enabled.h"
#include "../../gametank.h"

#ifdef ENABLE_MODULE_SIXBUTTONINPUT

unsigned char six_button_p1_enabled = 0;
unsigned char six_button_p2_enabled = 0;

#define BASE_EIGHT_MASK \
    (INPUT_MASK_SIX_BUTTON_UP | \
     INPUT_MASK_SIX_BUTTON_DOWN | \
     INPUT_MASK_SIX_BUTTON_LEFT | \
     INPUT_MASK_SIX_BUTTON_RIGHT | \
     INPUT_MASK_SIX_BUTTON_A | \
     INPUT_MASK_SIX_BUTTON_B | \
     INPUT_MASK_SIX_BUTTON_C | \
     INPUT_MASK_SIX_BUTTON_START)

#define EXTRA_FOUR_MASK \
    (INPUT_MASK_SIX_BUTTON_MODE | \
     INPUT_MASK_SIX_BUTTON_X | \
     INPUT_MASK_SIX_BUTTON_Y | \
     INPUT_MASK_SIX_BUTTON_Z)

#pragma optimize (push, off)
static unsigned char detect_six_button_port(volatile unsigned char *port) {
    unsigned char r0, r1, r2, r3, r4, r5, r6, r7;

    r0 = *port;
    r1 = *port;
    r2 = *port;
    r3 = *port;
    r4 = *port;
    r5 = *port;
    r6 = *port;
    r7 = *port;
    (void)r0;
    (void)r1;
    (void)r2;
    (void)r3;
    (void)r6;
    (void)r7;

    /*
     * A 6-button controller pulls the lower nibble lines low during the
     * identification step (so inverted bits 0..3 read high/set) before
     * presenting X, Y, Z, and Mode on r5. If r4 has all 4 low bits set
     * after inversion, treat the controller as 6-button capable.
     */
    if (((~r4) & 0x0Fu) == 0x0Fu) {
        /* Confirm r5 is not stuck all-zero (unplugged/shorted) */
        if (((~r5) & 0x0Fu) != 0x0Fu) {
            return 1;
        }
    }
    return 0;
}

void handshake_six_button_inputs(void) {
    /* Reset/align Player 1 select state via Player 2 port first */
    (void)*gamepad_2;
    six_button_p1_enabled = detect_six_button_port(gamepad_1);

    /* Align Player 2 select state via Player 1 port first */
    (void)*gamepad_1;
    six_button_p2_enabled = detect_six_button_port(gamepad_2);
}

void set_six_button_p1_enabled(unsigned char enabled) {
    six_button_p1_enabled = enabled ? 1 : 0;
}

void set_six_button_p2_enabled(unsigned char enabled) {
    six_button_p2_enabled = enabled ? 1 : 0;
}

void update_six_button_inputs(void) {
    unsigned char inputsA, inputsB;
    unsigned char r2, r3, r4, r5, r6, r7;
    int base_buttons;
    int extra_buttons = 0;

    /* Reset/align Player 1 select state via Player 2 port first */
    (void)*gamepad_2;

    /* Standard first pair for the 8 base buttons */
    inputsA = *gamepad_1;
    inputsB = *gamepad_1;
    base_buttons = ~((((int)inputsB) << 8) | (unsigned char)inputsA);
    base_buttons &= BASE_EIGHT_MASK;

    if (six_button_p1_enabled) {
        r2 = *gamepad_1;
        r3 = *gamepad_1;
        r4 = *gamepad_1;
        r5 = *gamepad_1;
        r6 = *gamepad_1;
        r7 = *gamepad_1;
        (void)r2;
        (void)r3;
        (void)r4;
        (void)r6;
        (void)r7;

        if (!(r5 & 0x02u)) extra_buttons |= INPUT_MASK_SIX_BUTTON_X;
        if (!(r5 & 0x04u)) extra_buttons |= INPUT_MASK_SIX_BUTTON_Y;
        if (!(r5 & 0x08u)) extra_buttons |= INPUT_MASK_SIX_BUTTON_Z;
        if (!(r5 & 0x01u)) extra_buttons |= INPUT_MASK_SIX_BUTTON_MODE;
        extra_buttons &= EXTRA_FOUR_MASK;
    }

    player1_old_buttons = player1_buttons;
    player1_buttons = (base_buttons | extra_buttons) & INPUT_MASK_SIX_BUTTON_ALL_KEYS;
    player1_new_buttons = player1_buttons & ~player1_old_buttons;

    /* Align Player 2 port cleanly */
    (void)*gamepad_1;
    inputsA = *gamepad_2;
    inputsB = *gamepad_2;
    base_buttons = ~((((int)inputsB) << 8) | (unsigned char)inputsA);
    base_buttons &= BASE_EIGHT_MASK;

    extra_buttons = 0;
    if (six_button_p2_enabled) {
        r2 = *gamepad_2;
        r3 = *gamepad_2;
        r4 = *gamepad_2;
        r5 = *gamepad_2;
        r6 = *gamepad_2;
        r7 = *gamepad_2;
        (void)r2;
        (void)r3;
        (void)r4;
        (void)r6;
        (void)r7;

        if (!(r5 & 0x02u)) extra_buttons |= INPUT_MASK_SIX_BUTTON_X;
        if (!(r5 & 0x04u)) extra_buttons |= INPUT_MASK_SIX_BUTTON_Y;
        if (!(r5 & 0x08u)) extra_buttons |= INPUT_MASK_SIX_BUTTON_Z;
        if (!(r5 & 0x01u)) extra_buttons |= INPUT_MASK_SIX_BUTTON_MODE;
        extra_buttons &= EXTRA_FOUR_MASK;
    }

    player2_old_buttons = player2_buttons;
    player2_buttons = (base_buttons | extra_buttons) & INPUT_MASK_SIX_BUTTON_ALL_KEYS;
    player2_new_buttons = player2_buttons & ~player2_old_buttons;
}
#pragma optimize (pop)

#endif /* ENABLE_MODULE_SIXBUTTONINPUT */