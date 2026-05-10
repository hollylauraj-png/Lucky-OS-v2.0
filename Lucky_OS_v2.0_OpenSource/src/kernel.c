/* Lucky OS v2.0 - Open Source Core by Lachie !!!! */
void draw_desktop(unsigned short* vm, int sel, char* app_name);
void run_flappy_pod(unsigned short* vm);
void run_cube_land(unsigned short* vm);
char* run_lucky_market(unsigned short* vm);
void run_settings(unsigned short* vm);
void wait(int speed);

int saved_world[80];
int world_has_save = 0;

void k_main() {
    unsigned short* video_memory = (unsigned short*)0xB8000;
    int mode = -1, selected = 1; 
    char* installed_app = ""; 
    for (int i = 0; i < 80 * 25; i++) video_memory[i] = (0x00 << 8) | ' ';
    char* m = "LUCKY OS v2.0: OPEN SOURCE ACTIVE!!!! PRESS 'H' FOR HOME!!!!";
    for (int i = 0; m[i] != '\0'; i++) video_memory[i] = (0x07 << 8) | m[i];
    while(1) {
        unsigned char scan;
        __asm__ volatile ("inb %%dx, %%al" : "=a" (scan) : "d" (0x60));
        if (scan == 0x23 && mode == -1) { mode = 0; draw_desktop(video_memory, selected, installed_app); wait(2); }
        if (mode == 0) {
            int max_sel = (installed_app[0] == '\0') ? 2 : 3;
            if (scan == 0x4B && selected > 0) { selected--; draw_desktop(video_memory, selected, installed_app); wait(3); } 
            if (scan == 0x4D && selected < max_sel) { selected++; draw_desktop(video_memory, selected, installed_app); wait(3); } 
            if (scan == 0x1C) { 
                if (selected == 0) { installed_app = run_lucky_market(video_memory); draw_desktop(video_memory, selected, installed_app); }
                if (selected == 1) { run_flappy_pod(video_memory); draw_desktop(video_memory, selected, installed_app); }
                if (selected == 2) { run_settings(video_memory); draw_desktop(video_memory, selected, installed_app); }
                if (selected == 3) { run_cube_land(video_memory); draw_desktop(video_memory, selected, installed_app); }
            }
        }
    }
}

void run_cube_land(unsigned short* vm) {
    int px = 40, py = 15;
    int cur[80];
    if (world_has_save) { for(int i=0; i<80; i++) cur[i] = saved_world[i]; } 
    else { for(int i=0; i<80; i++) cur[i] = 18; }
    while(1) {
        for (int i = 0; i < 80 * 25; i++) vm[i] = (0x33 << 8) | ' '; 
        for (int x = 0; x < 80; x++) for (int y = cur[x]; y < 25; y++) vm[y * 80 + x] = (0x22 << 8) | '#';
        vm[py * 80 + px] = (0x0F << 8) | 'L';
        unsigned char scan;
        __asm__ volatile ("inb %%dx, %%al" : "=a" (scan) : "d" (0x60));
        if (scan == 0x4B && px > 0) px--;
        if (scan == 0x4D && px < 79) px++;
        if (scan == 0x39 && py > 5) py -= 2;
        if (py < cur[px]-1) py++;
        if (scan == 0x1C) cur[px]--;
        if (scan == 0x0E) cur[px]++;
        if (scan == 0x01) {
            char* s = "SAVE WORLD? (Y/N)";
            for (int i=0; s[i]; i++) vm[12*80+31+i] = (0x0E << 8) | s[i];
            while(1) {
                __asm__ volatile ("inb %%dx, %%al" : "=a" (scan) : "d" (0x60));
                if (scan == 0x15) { for(int i=0; i<80; i++) saved_world[i] = cur[i]; world_has_save = 1; return; }
                if (scan == 0x31) return;
            }
        }
        wait(1);
    }
}

char* run_lucky_market(unsigned short* vm) {
    int app_sel = 2;
    char* apps[] = {"BROWSER", "TERMINAL", "CUBE LAND"};
    while(1) {
        for (int i = 0; i < 80 * 25; i++) vm[i] = (0x00 << 8) | ' ';
        for (int i = 0; i < 3; i++) {
            unsigned char col = (i == app_sel) ? 0x0B : 0x07;
            for (int j = 0; apps[i][j]; j++) vm[(6+i*2)*80+35+j] = (col<<8)|apps[i][j];
        }
        unsigned char scan;
        __asm__ volatile ("inb %%dx, %%al" : "=a" (scan) : "d" (0x60));
        if (scan == 0x48 && app_sel > 0) app_sel--;
        if (scan == 0x50 && app_sel < 2) app_sel++;
        if (scan == 0x1C) {
            char* q = "INSTALL? (Y/N)";
            for (int i=0; q[i]; i++) vm[15*80+33+i] = (0x0E << 8) | q[i];
            while(1) {
                __asm__ volatile ("inb %%dx, %%al" : "=a" (scan) : "d" (0x60));
                if (scan == 0x15) { wait(10); return apps[app_sel]; }
                if (scan == 0x31) break;
            }
        }
        if (scan == 0x01) return "";
        wait(2);
    }
}

void draw_desktop(unsigned short* vm, int sel, char* app_name) {
    for (int i = 0; i < 80 * 24; i++) vm[i] = (0x77 << 8) | ' '; 
    for (int i = 80 * 24; i < 80 * 25; i++) vm[i] = (0x08 << 8) | ' '; 
    char* menu[] = {"[ MARKET ]", "[ FLAPPY POD ]", "[ SETTINGS ]"};
    int offsets[] = {2, 18, 38};
    for(int m=0; m<3; m++) {
        unsigned char col = (sel == m) ? 0x0F : 0x07;
        for(int i=0; menu[m][i]; i++) vm[1920 + offsets[m] + i] = (col << 8) | menu[m][i];
    }
    if (app_name[0] != '\0') {
        unsigned char col = (sel == 3) ? 0x0F : 0x0B;
        vm[1970] = (col << 8) | '[';
        for (int i = 0; app_name[i]; i++) vm[1971 + i] = (col << 8) | app_name[i];
        vm[1971 + 9] = (col << 8) | ']';
    }
}

void run_settings(unsigned short* vm) {
    while(1) {
        for (int i = 0; i < 80 * 25; i++) vm[i] = (0x70 << 8) | ' ';
        unsigned char scan;
        __asm__ volatile ("inb %%dx, %%al" : "=a" (scan) : "d" (0x60));
        if (scan == 0x01) return;
        wait(2);
    }
}

void run_flappy_pod(unsigned short* vm) {
    int py = 12, pv = 0, px = 15;
    while(1) {
        unsigned char scan;
        __asm__ volatile ("inb %%dx, %%al" : "=a" (scan) : "d" (0x60));
        for (int i = 0; i < 80 * 25; i++) vm[i] = (0x77 << 8) | ' '; 
        vm[py * 80 + px] = (0x0F << 8) | 'i';
        pv += 1; py += pv / 2;
        if (py < 0 || py > 24 || scan == 0x01) return;
        if (scan == 0x1C) pv = -4;
        wait(1);
    }
}
void wait(int speed) { for (volatile int i = 0; i < 15000000 * speed; i++); }
