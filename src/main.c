#include "gt/gametank.h"
#include "gt/gfx/draw_queue.h"
#include "gt/feature/sixButtonInput/sixButtonInput.h"
#include "gt/feature/text/text.h"

char box_x = 30, box_y = 20;
char dx = 1, dy = 1;

void main () {
    text_load_font();
    handshake_six_button_inputs();//detects and enables 6-button functionality
    while (1) {                                     //  Run forever
        update_six_button_inputs();
        queue_clear_screen(3);
        queue_draw_box(box_x, box_y, 8, 8, 92);
        queue_clear_border(0);
        box_x += dx;
        box_y += dy;
        if(box_x == 1) {
            dx = 1;
        } else if(box_x == 119) {
            dx = -1;
        }
        if(box_y == 8) {
            dy = 1;
        } else if(box_y == 112) {
            dy = -1;
        }
 
        await_draw_queue();
        text_cursor_x = 10;
        text_color = TEXT_COLOR_WHITE;
        text_cursor_y = 10;
        if (player1_buttons & INPUT_MASK_A) text_print_string("A");
        text_cursor_y = 10;
        if (player1_buttons & INPUT_MASK_B) text_print_string("B");
        text_cursor_y = 10;
        if (player1_buttons & INPUT_MASK_C) text_print_string("C");
        text_cursor_y = 10;
        if (player1_buttons & INPUT_MASK_SIX_BUTTON_UP) text_print_string("U");
        text_cursor_y = 10;
        if (player1_buttons & INPUT_MASK_SIX_BUTTON_DOWN) text_print_string("D");
        text_cursor_y = 10;
        if (player1_buttons & INPUT_MASK_LEFT) text_print_string("L");
        text_cursor_y = 10;
        if (player1_buttons & INPUT_MASK_RIGHT) text_print_string("R");
        text_cursor_y = 10;
        if (player1_buttons & INPUT_MASK_SIX_BUTTON_START) text_print_string("S");
        text_cursor_y = 10;
        if (player1_buttons & INPUT_MASK_SIX_BUTTON_MODE) text_print_string("M");
        text_cursor_y = 10;
        if (player1_buttons & INPUT_MASK_SIX_BUTTON_X) text_print_string("X");
        text_cursor_y = 10;
        if (player1_buttons & INPUT_MASK_SIX_BUTTON_Y) text_print_string("Y");
        text_cursor_y = 10;
        if (player1_buttons & INPUT_MASK_SIX_BUTTON_Z) text_print_string("Z");
        await_vsync(1);
        flip_pages();
 
    }
}