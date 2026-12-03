#ifndef NOISE_H
#define NOISE_H

float noise(int IO, int mode, bool debug){
    display_t display;
    display_init(&display);
    displayFillScreen(&display, RGB_BLACK);

    // setup display
    uint8_t buffer_fx16G[FontxGlyphBufSize];
    uint8_t fontWidth_fx16G, fontHeight_fx16G;
    FontxFile fx16G[2];
    InitFontx(fx16G, "/boot/ILGH16XB.FNT", "");
    GetFontx(fx16G, 0, buffer_fx16G, &fontWidth_fx16G, &fontHeight_fx16G);
    char label[24];
    char msg[24];

    //set pin(s) for sending/receiving
    switchbox_set_pin(IO, SWB_UART1_TX);

    void send(int channel, uint8_t byte[]){
        int i = 0;
        while (byte[i] != '\0') {
            green_led_off(mode);
            uart_send (channel, byte[i]);
            printf("sent byte %c\n", byte[i]);
            sleep_msec(10);
            green_led_on(mode);
            i++;
        }
        green_led_on(mode);
    }

    int displayText(int x, int y, const char *text, uint16_t color)
    {
        static int call_count = 0;
        displayDrawString(&display, fx16G, x, y, (uint8_t *)text, color);
        call_count++;
        return call_count;
    }

    void up_arrow(int *per)
    {
        int xc = 120;        // Center X coordinate
        int tip_y = 60;      // Top tip of the arrow
        int base_y = 100;    // Bottom base of the arrowhead
        int half_width = 30; // Half of the total triangle width (60 pixels total)

        displayFillScreen(&display, RGB_BLACK);
        displayText(60,15,"Noise Submodule", RGB_BLUE);
        displayDrawFillRect(&display, 60, 40, 180, 200, RGB_BLUE);

        for (int y = tip_y; y <= base_y; y++) {
            int current_half_width =
                (int)((float)(y - tip_y) / (base_y - tip_y) * half_width);
            displayDrawLine(&display, xc - current_half_width, y,
                            xc + current_half_width, y, RGB_WHITE);
        }

        displayDrawFillRect(&display, 110, 100, 130, 160, RGB_WHITE);
        snprintf(label, sizeof(label), "Percentage:%d%%", *per);
        displayText(80, 40, "Increasing", RGB_WHITE);
        displayText(60, 220, label, RGB_WHITE);
    }

    void down_arrow(int *per)
    {
        int xc = 120;
        int base_y = 140;
        int tip_y = 175;
        int half_width = 30;

        displayFillScreen(&display, RGB_BLACK);
        displayText(60,15,"Noise Submodule", RGB_BLUE);
        displayDrawFillRect(&display, 60, 40, 180, 200, RGB_BLUE);
        for (int y = base_y; y <= tip_y; y++) {
            int current_half_width =
                (int)((float)(tip_y - y) / (tip_y - base_y) * half_width);
            displayDrawLine(&display, xc - current_half_width, y,
                            xc + current_half_width, y, RGB_WHITE);
        }
        displayDrawFillRect(&display, 110, 70, 130, 140, RGB_WHITE);
        snprintf(label, sizeof(label), "Percentage:%d%%", *per);
        displayText(80, 40, "Decreasing", RGB_WHITE);
        displayText(60, 220, label, RGB_WHITE);
    }

    void equal(int *per)
    {
        displayFillScreen(&display, RGB_BLACK);
        displayText(60,15,"Noise Submodule", RGB_BLUE);
        displayDrawFillRect(&display, 60, 40, 180, 200, RGB_BLUE);
        displayDrawFillRect(&display, 90, 70, 110, 170, RGB_WHITE);
        displayDrawFillRect(&display, 130, 70, 150, 170, RGB_WHITE);
        snprintf(label, sizeof(label), "Percentage:%d%%", *per);
        displayText(85, 40, "Constant", RGB_WHITE);
        displayText(60, 220, label, RGB_WHITE);
    }

    int per;
    int prev_action = -1; // 0 = equal, 1 = up, 2 = down
    int prev_per = -1;
    //int action;
    float vol;
    int acu = 5; //accurecy
    char *str = "Percentage:";
    displayText(60, 220, str, RGB_WHITE);

    while (get_button_state(3) == 0) {
/*
        if (get_button_state(BUTTON0) == 1) {
            action = 0;
        } else if (get_button_state(BUTTON1) == 1) {
            action = 1;
        } else if (get_button_state(BUTTON2) == 1) {
            action = 2;
        }

        

        if (action != prev_action || per != prev_per) {
            if (action == 1 || per - prev_per > 10) {
                up_arrow(&per);
            } else if (action == 2 || per - prev_per < -10) {
                down_arrow(&per);
            } else if (action == 0 || per - prev_per < 10 || per - prev_per > -10){
                equal(&per);
            } 
        }
*/
        vol = adc_read_channel(ADC1);
        per = 100 * vol;
        if(debug){
            printf("volume: %f percentage: %d\n", vol, per);
        }
        snprintf(label, sizeof(label), "%d%%", per);
        snprintf(msg, sizeof(msg), "%f", vol);
        displayDrawFillRect(&display, 148, 220, 180, 201, RGB_BLACK);
        displayText(148, 220, label, RGB_WHITE);
        send(1, (uint8_t *)msg);

            if((prev_action != 0 && per - prev_per < acu && per - prev_per > -acu) || (prev_action != 0 && per < 1)){
                equal(&per);
                prev_action = 0;
                prev_per = per;
            } else if(prev_action != 1 && per - prev_per > acu){
                up_arrow(&per);
                prev_action = 1;
                prev_per = per;
            } else if(prev_action != 2 && per - prev_per < - acu){
                printf("action: %d\n", prev_action);
                down_arrow(&per);
                prev_action = 2;
                prev_per = per;
            }
        
        
        
        sleep_msec(50);
    }
    return vol;
}
#endif