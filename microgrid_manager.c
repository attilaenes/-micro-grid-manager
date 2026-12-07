

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define GROUP_ID 5 // group id calculated as 5
#define senaryo_sayisi 12
#define kayit 10000

void ekrani_yazdir(int tur, int saat, int hava, int gunes, int ruzgar, int dizel_kw, int tuketim, double batarya, int puan, int ariza, int kritik_batarya, int ani_talep);
int menu();
void islem_yap(int secim, int *dizel_kw, double *batarya, int uretim, int tuketim, int *puan, int *dogru, int *yanlis, int *ariza);
void sonuc_raporu(int tur, int puan, int dogru, int yanlis, double batarya, int gecmis[], int dizel_tur, int dizel_maliyet);

int main() {
    // Calculation of initial parameters
    double ilk_batarya = 40.0 + (GROUP_ID % 30);
    int kapasite = 800 + (GROUP_ID * 10);
    int kritik_batarya = 15 + (GROUP_ID % 10);
    int dizel_fiyat = 4 + (GROUP_ID % 4);

    double mevcut_batarya = ilk_batarya;
    int puan = 0;
    int dogru_sayisi = 0;
    int yanlis_sayisi = 0;


    int dizel_calisiyor = 0;
    int dizel_tur_sayisi = 0;
    int bozuk_ekipman = 0;

    int anlik_tur = 0;
    int oyun_devam = 1;
    int tercih;

    srand(time(NULL));

    int veriler[senaryo_sayisi][5] = {
        {6,  50,  120, 300, 0},
        {8,  288, 80,  500, 0},
        {10, 350, 110, 520, 1},
        {12, 380, 60,  600, 0},
        {14, 300, 90,  560, 0},
        {16, 200, 140, 520, 2},
        {18, 100, 160, 480, 1},
        {20, 20,  130, 440, 0},
        {22, 0,   110, 400, 0},
        {0,  0,   90,  360, 0},
        {2,  0,   70,  320, 0},
        {4,  20,  80,  280, 0}
    };

    int tuketimler[kayit];
//
    printf("MICRO-GRID MANAGER\n");
    printf("Group ID: %d\n", GROUP_ID);
    printf("Starting Battery: %%%.0f\n", ilk_batarya);
    printf("Battery Capacity: %d kWh\n", kapasite);
    printf("Diesel Cost: %d TL/kWh\n", dizel_fiyat);
    printf("Press ENTER to start...\n");
    getchar();

    while (oyun_devam == 1 ) {
        int tur = anlik_tur%senaryo_sayisi;
        int s = veriler[tur][0];
        int g = veriler[tur][1];
        int r = veriler[tur][2];
        int t = veriler[tur][3];
        int h = veriler[tur][4];
        int ani_talep = 0;
        // If the equipment is working simulate a 25% chance of failure each turn
        if (bozuk_ekipman == 0) {
            int sans = rand() % 4;
            if (sans == 0) {
                bozuk_ekipman = 1;
            }
        }
        // 20% chance of a sudden demand increase from the factory (extra 250 kW) each turn
        if (rand() % 5 == 0) {
            t += 250;
            ani_talep = 1;
        }

        int toplam_enerji = g + r + dizel_calisiyor;

        ekrani_yazdir(anlik_tur + 1, s, h, g, r, dizel_calisiyor, t, mevcut_batarya, puan, bozuk_ekipman, kritik_batarya, ani_talep);

        tercih = menu();
        while (tercih == -1) {
            tercih = menu();
        }

        if (tercih == 0) {
            oyun_devam = 0;
            break;
        }

        islem_yap(tercih, &dizel_calisiyor, &mevcut_batarya, toplam_enerji, t, &puan, &dogru_sayisi, &yanlis_sayisi, &bozuk_ekipman);

        if (dizel_calisiyor > 0) {
            dizel_tur_sayisi++;
        }

        if (anlik_tur<kayit) {
            tuketimler[anlik_tur] = t;
        }

        printf("\nPress ENTER to continue...\n");
        getchar();

        anlik_tur++;
    }

    int toplam_dizel_maliyet = dizel_tur_sayisi * 300 * dizel_fiyat;

    sonuc_raporu(anlik_tur, puan, dogru_sayisi, yanlis_sayisi, mevcut_batarya, tuketimler, dizel_tur_sayisi, toplam_dizel_maliyet);

    return 0;
}


// FUNCTION 1 : PRINTING SCREEN

void ekrani_yazdir(int tur, int saat, int hava, int gunes, int ruzgar, int dizel_kw, int tuketim, double batarya, int puan, int ariza, int kritik_batarya, int ani_talep) {
    int toplam = gunes + ruzgar + dizel_kw;
    int fark = toplam - tuketim;

    printf("\n-------------------------------------------------\n");
    printf("TURN: %d \t\t TIME: %02d:00 ", tur, saat);

    if(hava == 0) printf("[Sunny]\n");
    else if(hava == 1) printf("[Cloudy]\n");
    else printf("[Rainy]\n");

    printf("Group ID: %d \t Score: %d \n", GROUP_ID, puan);
    printf("PRODUCTION:\n");
    printf("Solar: %d kW\n", gunes);
    printf("Wind: %d kW\n", ruzgar);
    printf("Diesel: %d kW\n", dizel_kw);
    printf("Total Production: %d kW\n", toplam);
    printf("Total Consumption: %d kW\n", tuketim);

    printf("Battery: %.1f%% [", batarya);
    for (int i = 0; i < 10; i++) {
        if (i < batarya / 10) {
            printf("#");
        } else {
            printf(" ");
        }
    }
    printf("]\n");

    printf("Difference: %d kW ", fark);
    if (fark < 0) {
        printf("[CRITICAL DEFICIT!]\n");
    } else {
        printf("\n");
    }

    if (batarya <= kritik_batarya) {
        printf("!! CRITICAL BATTERY LEVEL !!\n");
    }
    if (ani_talep == 1) {
        printf("!!! SUDDEN DEMAND INCREASE !!!\n");
    }
    if (ariza == 1) {
        printf("!!! WARNING: EQUIPMENT FAILURE !!!\n");
    }
    printf("-------------------------------------------------\n");
}


// FUNCTION 2 : SHOW MENU AND GET CHOICE

int menu() {
    int secim;
    printf("ACTIONS:\n");
    printf("1) Store energy to battery\n");
    printf("2) Use battery power\n");
    printf("3) Turn diesel ON/OFF\n");
    printf("4) Shed factory load\n");
    printf("5) Repair equipment\n");
    printf("6) Wait and observe\n");
    printf("0) End shift\n");
    printf("Your choice (0-6): ");

    if (scanf("%d", &secim) != 1) {
        while (getchar() != '\n');
        printf("\nERROR: Invalid input!\n");
        return -1;
    }
    while (getchar() != '\n');

    if (secim < 0 || secim > 6) {
        printf("\nERROR: Select between 0 and 6.\n");
        return -1;
    }
    return secim;
}


// FUNCTION 3 : PERFORM CALCULATIONS BASED ON SELECTED CHOICE

void islem_yap(int secim, int *dizel_kw, double *batarya, int uretim, int tuketim, int *puan, int *dogru, int *yanlis, int *ariza) {
    int acik = uretim - tuketim; // Uretim fazlasi (+) veya enerji acigi (-) durumu

    if (secim == 1) {
        // If there is excess production, store it in the battery with a 10% conversion rate
        if (acik > 0) {
            *batarya = *batarya + (acik / 10.0);
            if (*batarya > 100.0) *batarya = 100.0;
            printf(">>>> RESULT: Energy stored in battery.\n");
            *puan += 15;
            (*dogru)++;
        } else {
            printf(">>>> ERROR: No excess energy to store.\n");
            *puan -= 5;
            (*yanlis)++;
        }
    }
    else if (secim == 2) {
        // If there is an energy deficit and the battery has charge, meet the deficit from the battery
        if (acik < 0 && *batarya > 0) {
            *batarya = *batarya - (-acik / 10.0);
            if (*batarya < 0) *batarya = 0;
            printf(">>>> RESULT: Battery power used. New: %.1f%%\n", *batarya);
            *puan += 15;
            (*dogru)++;
        } else {
            printf(">>>> ERROR: Not enough battery.\n");
            *puan -= 10;
            (*yanlis)++;
        }
    }
    else if (secim == 3) { // If diesel generator is ON turns it OFF or OFF to ON.
        if (*dizel_kw == 0) {
            *dizel_kw = 300;
            printf(">>>> RESULT: Diesel generator ACTIVATED.\n");
            printf("Diesel output: 300 kW. Cost penalty applied.\n");
            *puan += 10;
        } else {
            *dizel_kw = 0;
            printf(">>>> RESULT: Diesel generator DEACTIVATED.\n");
            *puan += 5;
        }
        (*dogru)++;
    }
    else if (secim == 4) { // If there is a critical energy deficit (more than -100 kW), shed factory load
        if (acik < -100) {
            printf(">>>> RESULT: Factory load shed.\n");
            *puan += 10;
            (*dogru)++;
        } else {
            printf(">>>> WARNING: Unnecessary load shedding.\n");
            *puan -= 10;
            (*yanlis)++;
        }
    }
    else if (secim == 5) {
        //1- If there is any equipment failure, repair it and reward player .

        // 2-If there is no failure, selecting this will not do anything.
        if (*ariza == 1) {
            *ariza = 0;
            printf(">>>> RESULT: Equipment repaired!\n");
            *puan += 20;
            (*dogru)++;
        } else {
            printf(">>>> INFO: Equipment is already working.\n");
        }
    }
    else if (secim == 6) {
        // 1- If deficit is between 0 and 100 reward player.
       // 2- Penalty points will be deduced if the player waits while there is a critical deficit or energy waste.
        printf(">>>> RESULT: Waited.\n");

        if (acik >= 0 && acik <= 100) {
            *puan += 5;
            (*dogru)++;
        } else {
            *puan -= 5;
            (*yanlis)++;
        }
    }
}


// FUNCTION 4 : END SCREEN (REPORT)

void sonuc_raporu(int tur, int puan, int dogru, int yanlis, double batarya, int gecmis[], int dizel_tur, int dizel_maliyet) {
    int toplam = 0;
    double ortalama = 0.0;

    // Sum the values saved in the 'tuketimler' array throughout the game to calculate the average
    for (int i = 0; i < tur; i++) {
        toplam += gecmis[i];
    }

    if (tur > 0) {
        ortalama = (double)toplam / tur;
    }

    printf("\n=================================================\n");
    printf("END OF SHIFT REPORT\n");
    printf("=================================================\n");
    printf("Group ID       : %d\n", GROUP_ID);
    printf("Total Turns    : %d\n", tur);
    printf("-------------------------------------------------\n");
    printf("Total Score    : %d\n", puan);
    printf("Correct Decisions: %d\n", dogru);
    printf("Wrong Decisions  : %d\n", yanlis);
    printf("Final Battery  : %.1f%%\n", batarya);
    printf("Avg. Consumption   : %.1f kW\n", ortalama);
    printf("Diesel Usage   : %d turns\n", dizel_tur);
    printf("Total Diesel Cost: %d TL\n", dizel_maliyet);
    printf("=================================================\n");

    if (puan >= 100) printf("PERFORMANCE: EXCELLENT. You managed the grid successfully.\n");
    else if (puan >= 50) printf("PERFORMANCE: GOOD.\n");
    else if (puan > 0) printf("PERFORMANCE: AVERAGE.\n");
    else printf("PERFORMANCE: NEEDS IMPROVEMENT.\n");

    printf("=================================================\n");
}
