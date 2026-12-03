#ifndef DECISION_MAKING_H
#define DECISION_MAKING_H

void decision_making(int IO_0, int IO_1, int IO_2, int mode, bool debug){
    display_t display;
    display_init(&display);
    
    // setup display
    uint8_t buffer_fx16G[FontxGlyphBufSize];
    uint8_t fontWidth_fx16G, fontHeight_fx16G;
    FontxFile fx16G[2];
    InitFontx(fx16G, "/boot/ILGH16XB.FNT", "");
    GetFontx(fx16G, 0, buffer_fx16G, &fontWidth_fx16G, &fontHeight_fx16G);

    switchbox_set_pin(IO_0, SWB_UART0_RX);
    switchbox_set_pin(IO_1, SWB_UART1_RX);
    switchbox_set_pin(IO_2, SWB_UART0_TX); 



    //function for sending bytes - channel: 0/1, byte: uint8_t byte[] = "str"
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
    char msg[32] = {};
    //function for receiving bytes - channel: 0/1
    char* recv(int channel){
        int i = 0;
        
        printf("listening\n");
        while(msg[i] != 10){
            msg[i] = uart_recv(channel);
            printf("%c", msg[i]);
            i++;
        }
        printf("\n");
        return msg;
    }

    void grid(void){
        int x_start = 60;
        int x_end = 180;
        int y_start = 60;
        int y_end = 180;
        int step = 24;

        for (int x = x_start; x <= x_end; x += step) {
            displayDrawLine(&display, x, y_start, x, y_end, RGB_WHITE);
        }

        for (int y = y_start; y <= y_end; y += step) {
            displayDrawLine(&display, x_start, y, x_end, y, RGB_WHITE);
        }

        displayDrawString(&display, fx16G, 62, 55, (uint8_t *)"F1 F2 F3 F4 F5", RGB_GREEN);
        displayDrawString(&display, fx16G, 40, 77, (uint8_t *)"A1", RGB_GREEN);
        displayDrawString(&display, fx16G, 40, 102, (uint8_t *)"A2", RGB_GREEN);
        displayDrawString(&display, fx16G, 40, 127, (uint8_t *)"A3", RGB_GREEN);
        displayDrawString(&display, fx16G, 40, 152, (uint8_t *)"A4", RGB_GREEN);
        displayDrawString(&display, fx16G, 40, 177, (uint8_t *)"A5", RGB_GREEN);
    }

    void coloursquare(int col, int row, uint16_t color){
        if (col < 0 || col >= 5 || row < 0 || row >= 5) {
            return;
        }
        int x1 = 60 + col * 24 + 1;
        int y1 = 60 + row * 24 + 1;
        int x2 = 60 + (col + 1) * 24 - 1;
        int y2 = 60 + (row + 1) * 24 - 1;
        displayDrawFillRect(&display, x1, y1, x2, y2, color);
    
    }

    grid();
    coloursquare(4, 4, RGB_GREEN);
    sleep_msec(1000);
    coloursquare(4, 3, RGB_GREEN);
    sleep_msec(1000);
    coloursquare(3, 3, RGB_GREEN);
    sleep_msec(1000);
    coloursquare(3, 2, RGB_GREEN);
    sleep_msec(1000);
    coloursquare(2, 2, RGB_GREEN);
    sleep_msec(1000);
    coloursquare(2, 1, RGB_GREEN);
    sleep_msec(1000);
    coloursquare(2, 0, RGB_GREEN);
    sleep_msec(1000);
    coloursquare(1, 0, RGB_GREEN);
    sleep_msec(1000);
    coloursquare(0, 0, RGB_GREEN);
    sleep_msec(1000);            
    

    float amp = 0;
    float fre = 0;
    int bpm;
    float vol;

    while(get_button_state(3) == 0){
        //connect to HB module
        if(uart_has_data(0)){
            recv(0);
            sscanf(msg, "%d", &bpm);       
        }
        //connect to NO module
        if(uart_has_data(1)){
            recv(1);
            sscanf(msg, "%f", &vol);
        }
        if(get_button_state(BUTTON0) == 1){
            uint8_t byte[] = "1\n";
            send(0, byte);
            wait_until_button_released (BUTTON0);
        }
        if(debug){
            printf("amplitude: %f\n", amp);
            printf("frequency: %f\n", fre);
        }
    }
}
#endif