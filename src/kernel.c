/* Lucky OS v2.0 - Real Panic Edition by Lachie !!!! */
void draw_desktop(unsigned short* vm, int sel, char apps[10][16], int count, int theme);
void run_terminal(unsigned short* vm);
void run_matrix(unsigned short* vm);
void run_panic(unsigned short* vm);
void run_cube_land(unsigned short* vm);
void run_browser(unsigned short* vm);
char* run_lucky_market(unsigned short* vm);
int run_settings(unsigned short* vm, int* theme_ref);
void wait(int speed);

int saved_world[80];
int world_has_save = 0;
int global_theme = 0x77;

char scancode_to_char(unsigned char scan) {
    if (scan == 0x1E) return 'a'; if (scan == 0x30) return 'b'; if (scan == 0x2E) return 'c';
    if (scan == 0x20) return 'd'; if (scan == 0x12) return 'e'; if (scan == 0x21) return 'f';
    if (scan == 0x22) return 'g'; if (scan == 0x23) return 'h'; if (scan == 0x17) return 'i';
    if (scan == 0x24) return 'j'; if (scan == 0x25) return 'k'; if (scan == 0x26) return 'l';
    if (scan == 0x32) return 'm'; if (scan == 0x31) return 'n'; if (scan == 0x18) return 'o';
    if (scan == 0x19) return 'p'; if (scan == 0x10) return 'q'; if (scan == 0x13) return 'r';
    if (scan == 0x1F) return 's'; if (scan == 0x14) return 't'; if (scan == 0x16) return 'u';
    if (scan == 0x2F) return 'v'; if (scan == 0x11) return 'w'; if (scan == 0x2D) return 'x';
    if (scan == 0x15) return 'y'; if (scan == 0x2C) return 'z'; if (scan == 0x39) return ' ';
    return 0;
}

int strcmp(char* s1, char* s2) {
    while (*s1 && (*s1 == *s2)) { s1++; s2++; }
    return *(unsigned char*)s1 - *(unsigned char*)s2;
}

void k_main() {
    unsigned short* vm = (unsigned short*)0xB8000;
    for (int i = 0; i < 80 * 25; i++) vm[i] = (0x1F << 8) | ' ';
    char* h = "LUCKY KERNEL READY!!!! PRESS 'H' FOR DESKTOP!!!!";
    for (int i = 0; h[i]; i++) vm[i] = (0x1F << 8) | h[i];
    int mode = -1, sel = 0, count = 0; char apps[10][16];
    for(int i=0; i<10; i++) apps[i][0] = '\0';
    while(1) {
        unsigned char scan; __asm__ volatile ("inb %%dx, %%al" : "=a" (scan) : "d" (0x60));
        if (scan == 0x23 && mode == -1) { mode = 0; draw_desktop(vm, sel, apps, count, global_theme); wait(2); }
        if (mode == 0) {
            int total = 2 + count;
            if (scan == 0x4B && sel > 0) { sel--; draw_desktop(vm, sel, apps, count, global_theme); wait(3); }
            if (scan == 0x4D && sel < total - 1) { sel++; draw_desktop(vm, sel, apps, count, global_theme); wait(3); }
            if (scan == 0x1C) {
                if (sel == 0) { char* r = run_lucky_market(vm); if (r[0] != '\0' && count < 10) { int j=0; while(r[j]) { apps[count][j] = r[j]; j++; } apps[count][j] = '\0'; count++; } draw_desktop(vm, sel, apps, count, global_theme); }
                else if (sel == 1) { run_settings(vm, &global_theme); draw_desktop(vm, sel, apps, count, global_theme); }
                else if (sel >= 2) { char f = apps[sel-2][0]; if (f == 'B') run_browser(vm); else if (f == 'T') run_terminal(vm); else if (f == 'C') run_cube_land(vm); draw_desktop(vm, sel, apps, count, global_theme); }
            }
        }
    }
}

int run_settings(unsigned short* vm, int* theme_ref) {
    int s_sel = 0;
    char* opt[] = {
        "1. CPU TURBO MODE", "2. RAM CLEANER   ", "3. HACKER CONSOLE", "4. DISK CHECKER  ",
        "5. SYSTEM SOUNDS ", "6. NETWORK STATUS", "7. RECOVERY TOOL ", "8. POWER OPTIONS ",
        "9. DEV TOOLS     ", "10. KERNEL LOGS  ", "REAL KERNEL PANIC"
    };
    while(1) {
        for (int i = 0; i < 80 * 25; i++) vm[i] = (0x70 << 8) | ' ';
        for (int i = 0; i < 11; i++) {
            unsigned char col = (i == s_sel) ? 0x0F : 0x78;
            for (int j = 0; opt[i][j]; j++) vm[(4+i)*80+25+j] = (col<<8)|opt[i][j];
        }
        unsigned char scan; __asm__ volatile ("inb %%dx, %%al" : "=a" (scan) : "d" (0x60));
        if (scan == 0x48 && s_sel > 0) { s_sel--; wait(1); }
        if (scan == 0x50 && s_sel < 10) { s_sel++; wait(1); }
        
        if (scan == 0x1C) {
            if (s_sel == 10) { // REAL KERNEL PANIC !!!!
                for (int i = 0; i < 80 * 25; i++) vm[i] = (0x4F << 8) | ' ';
                char* m = "CRITICAL ERROR: REAL KERNEL PANIC!!!! RESTART VM NOW!!!!";
                for (int i = 0; m[i]; i++) vm[12*80+12+i] = (0x4F << 8) | m[i];
                __asm__ volatile ("cli; hlt"); // KILLS THE CPU !!!!
            } else {
                char* res = "SETTING ACTIVATED!!!!";
                for(int i = 0; res[i]; i++) vm[20*80+30+i] = (0x0A << 8) | res[i];
                wait(10);
            }
        }
        if (scan == 0x01) return 0;
        wait(1);
    }
}

/* ... Terminal, Matrix, Market, etc ... */
void run_terminal(unsigned short* vm) { char input[16]; int idx = 0, root = 0; for(int i=0; i<16; i++) input[i]=0; while(1) { for (int i = 0; i < 80 * 25; i++) vm[i] = (0x00 << 8) | ' '; char* p = root ? "root# " : "user$ "; for(int i=0; p[i]; i++) vm[3*80+2+i] = (0x07<<8)|p[i]; for(int i=0; i<idx; i++) vm[3*80+12+i] = (0x0F<<8)|input[i]; unsigned char s; __asm__ volatile ("inb %%dx, %%al" : "=a" (s) : "d" (0x60)); char c = scancode_to_char(s); if (c && idx < 15) { input[idx++] = c; wait(1); } if (s == 0x1C) { input[idx] = '\0'; if (strcmp(input, "matrix") == 0) run_matrix(vm); if (strcmp(input, "su") == 0) root = 1; idx = 0; } if (s == 0x01) return; wait(1); } }
void run_matrix(unsigned short* vm) { int p[80]; for(int i=0;i<80;i++) p[i]=i%25; while(1) { for(int x=0;x<80;x++){ vm[p[x]*80+x]=(0x02<<8)|('0'+(p[x]%10)); p[x]=(p[x]+1)%25; } unsigned char s; __asm__ volatile ("inb %%dx, %%al" : "=a" (s) : "d" (0x60)); if(s==0x1C) return; wait(1); } }
char* run_lucky_market(unsigned short* vm) { int app_sel = 0; static char* ops[] = {"BROWSER", "TERMINAL", "CUBE LAND"}; while(1) { for (int i = 0; i < 80 * 25; i++) vm[i] = (0x00 << 8) | ' '; for (int i = 0; i < 3; i++) { unsigned char col = (i == app_sel) ? 0x0B : 0x07; for (int j = 0; ops[i][j]; j++) vm[(6+i*2)*80+35+j] = (col<<8)|ops[i][j]; } unsigned char scan; __asm__ volatile ("inb %%dx, %%al" : "=a" (scan) : "d" (0x60)); if (scan == 0x48 && app_sel > 0) app_sel--; if (scan == 0x50 && app_sel < 2) app_sel++; if (scan == 0x1C) { char* q = "INSTALL? (Y/N)"; for (int i=0; q[i]; i++) vm[15*80+33+i] = (0x0E << 8) | q[i]; while(1) { __asm__ volatile ("inb %%dx, %%al" : "=a" (scan) : "d" (0x60)); if (scan == 0x15) { wait(5); return ops[app_sel]; } if (scan == 0x31) break; } } if (scan == 0x01) return ""; wait(1); } }
void run_browser(unsigned short* vm) { while(1) { for (int i = 0; i < 80 * 25; i++) vm[i] = (0x07 << 8) | ' '; char* g = "Google Search"; for(int i=0; g[i]; i++) vm[5*80+33+i] = (0x09<<8)|g[i]; unsigned char scan; __asm__ volatile ("inb %%dx, %%al" : "=a" (scan) : "d" (0x60)); if (scan==0x01) return; wait(1); } }
void run_cube_land(unsigned short* vm) { int px=40, py=15; while(1) { for(int i=0;i<80*25;i++) vm[i]=(0x33<<8)|' '; vm[py*80+px]=(0x0F<<8)|'L'; unsigned char s; __asm__ volatile ("inb %%dx, %%al" : "=a" (s) : "d" (0x60)); if(s==0x4B) px--; if(s==0x4D) px++; if(s==0x01) return; wait(1); } }
void draw_desktop(unsigned short* vm, int sel, char apps[10][16], int count, int theme) {
    for (int i = 0; i < 80 * 24; i++) vm[i] = (theme << 8) | ' '; 
    for (int i = 80 * 24; i < 80 * 25; i++) vm[i] = (0x08 << 8) | ' '; 
    int off = (sel > 4) ? (sel - 4) * 12 : 0;
    char* sys[] = {"[ MARKET ]", "[ SETTINGS ]"};
    int pos[] = {2, 15};
    for(int m=0; m<2; m++) { int fp = pos[m] - off; if (fp > 0 && fp < 70) { unsigned char col = (sel == m) ? 0x0F : 0x07; for(int i=0; sys[m][i]; i++) vm[1920 + fp + i] = (col << 8) | sys[m][i]; } }
    for(int a=0; a<count; a++) { int fp = (30 + (a * 12)) - off; if (fp > 0 && fp < 75) { unsigned char col = (sel == a+2) ? 0x0F : 0x0B; vm[1920 + fp] = (col << 8) | '['; for(int i=0; apps[a][i] && i < 8; i++) vm[1920 + fp + 1 + i] = (col << 8) | apps[a][i]; vm[1920 + fp + 9] = (col << 8) | ']'; } }
}
void wait(int speed) { for (volatile int i = 0; i < 200000 * speed; i++); }
