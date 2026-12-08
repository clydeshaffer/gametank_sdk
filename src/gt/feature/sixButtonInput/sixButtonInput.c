#include "../../input.h"
#include "sixButtonInput.h"
#include "../../../gen/modules_enabled.h"
#include "../../gametank.h"

#ifdef ENABLE_MODULE_SIXBUTTONINPUT

#pragma optimize (push, off)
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
    base_buttons &= (INPUT_MASK_SIX_BUTTON_UP |
                     INPUT_MASK_SIX_BUTTON_DOWN |
                     INPUT_MASK_SIX_BUTTON_LEFT |
                     INPUT_MASK_SIX_BUTTON_RIGHT |
                     INPUT_MASK_SIX_BUTTON_A |
                     INPUT_MASK_SIX_BUTTON_B |
                     INPUT_MASK_SIX_BUTTON_C |
                     INPUT_MASK_SIX_BUTTON_START);

    /* Advance through remaining reads; r5 carries X, Y, Z, and Mode */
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

    player1_old_buttons = player1_buttons;
    player1_buttons = (base_buttons | extra_buttons) & INPUT_MASK_SIX_BUTTON_ALL_KEYS;
    player1_new_buttons = player1_buttons & ~player1_old_buttons;

    /* Align Player 2 port cleanly */
    (void)*gamepad_1;
    inputsA = *gamepad_2;
    inputsB = *gamepad_2;
    player2_old_buttons = player2_buttons;
    player2_buttons = ~((((int)inputsB) << 8) | (unsigned char)inputsA);
    player2_buttons &= (INPUT_MASK_SIX_BUTTON_UP |
                        INPUT_MASK_SIX_BUTTON_DOWN |
                        INPUT_MASK_SIX_BUTTON_LEFT |
                        INPUT_MASK_SIX_BUTTON_RIGHT |
                        INPUT_MASK_SIX_BUTTON_A |
                        INPUT_MASK_SIX_BUTTON_B |
                        INPUT_MASK_SIX_BUTTON_C |
                        INPUT_MASK_SIX_BUTTON_START);
    player2_new_buttons = player2_buttons & ~player2_old_buttons;
}
#pragma optimize (pop)

#endif /* ENABLE_MODULE_SIXBUTTONINPUT */