#ifndef HEARTBEAT_H
#define HEARTBEAT_H



int heartbeat(int IO, int mode, bool debug){
    
    display_t display;
    display_init(&display);
    //displayFillScreen(&display, RGB_BLACK);

    // setup display
    uint8_t buffer_fx16G[FontxGlyphBufSize];
    uint8_t fontWidth_fx16G, fontHeight_fx16G;
    FontxFile fx16G[2];
    InitFontx(fx16G, "/boot/ILGH16XB.FNT", "");
    GetFontx(fx16G, 0, buffer_fx16G, &fontWidth_fx16G, &fontHeight_fx16G);

    //set pin(s) for sending/receiving
    switchbox_set_pin(IO, SWB_UART0_TX);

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

    int y1 = 2;
    int y2 = 2;
    int xh = 20 + 1;    
    int line[240] = {}; 

    int displayHeartbeat(int sx1, int sy1, int sx2, int sy2, int size){
        int y;
        int p;

            y = adc_read_channel_raw(ADC0) / (65535/(sy2 - sy1)) + sy1 + 1;
            
            if(y >= 239){
                line[xh] = 239;
            }else if(y < 1){
                line[xh] = 1;
            }else{
                line[xh] = y;
            }

            if(debug){
                printf("x: %d y: %d\n", xh, y);
            }

            for(int i = 0; i < size; i++){
                p = xh + 10 + i;
                if(p > sx2 - 1){
                    p = p - sx2 + sx1 + 2;
                }
                y1 = line[p - 1] + i;
                y2 = line[p] + i;

                if(y2 > sy2){
                    y2 = sy2 - 2;
                }else if(y2 < 1){
                    y2 = sy1 + 2;
                }
                if(y1 > sy2){
                    y1 = sy2 - 2;
                }else if(y1 <= sy1 + 2){
                    y1 = sy1 + 2;
                }

                displayDrawLine(&display, p, y1, p, y2, RGB_BLACK);
                //displayDrawRect(&display, x, 0, x+10, 239, RGB_BLACK);
                p = xh + i;
                y1 = line[p - 1] + i;
                y2 = line[p] + i;

                if(y2 > sy2){
                    y2 = sy2 - 2;
                }else if(y2 < 1){
                    y2 = sy1 + 2;
                }
                if(y1 > sy2){
                    y1 = sy2 - 2;
                }else if(y1 <= sy1 + 1){
                    y1 = sy1 + 2;
                }

                displayDrawLine(&display, xh, y1, xh, y2, RGB_RED);
            }            
            if(xh < sx2 - 2){
                xh = xh + size;
            }else{
                xh = sx1 + 1; 
            }
            display_set_flip(&display, true, false);
            sleep_msec(5);
            
        return xh;
    }

        //char *mode;
        //float interval;
        int bpm;
        int t = 0;
        char label[24] = {};
        uint8_t end[1] = {};
        end[1] = 10;

        while(get_button_state(3) == 0){
            bpm = 0;
            for(int i = 0; i < 239; i++){
                //printf("%d\n", line[i + 1] - line[i]);
                if(line[i + 1] - line[i] > 10){
                    bpm++;
                }
            }
            bpm--;
            if(bpm != t){
                display_set_flip(&display, true, true);
                snprintf(label, sizeof(label), "%d", bpm);
                displayDrawFillRect(&display, 32, 64, 120, 48, RGB_BLACK);
                displayDrawString(&display, fx16G, 32, 64, (uint8_t *)label, RGB_RED);
                send(0, (uint8_t *)label);
                send(0, (uint8_t *)end);
                display_set_flip(&display, true, false);
            }
            displayHeartbeat(20, 40, 220, 140, 1);
            t = bpm;
        }
    return bpm;
}

#endif