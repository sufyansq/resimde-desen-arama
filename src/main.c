/* 230710077 - Sufian Samih Abedalqader ALQATAWNA */
/* Ders: Algoritma ve Programlamaya Giris - Proje: Resimde Desen Arama */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RESIM_SATIR     25
#define RESIM_SUTUN     80
#define MAX_DESEN_SATIR 15
#define MAX_DESEN_SUTUN 20
#define SATIR_TAMPON    256

/* Bir desenin kodunu, boyutlarini ve karakter matrisini tutan yapi */
typedef struct {
    int  kod;
    int  satir;
    int  sutun;
    char veri[MAX_DESEN_SATIR][MAX_DESEN_SUTUN + 1];
} Desen;

/* Altprogram prototipleri (global degisken kullanilmamistir) */
static void satir_sonu_temizle(char *satir);
static int  resim_oku(const char *dosya_adi,
                      char resim[RESIM_SATIR][RESIM_SUTUN + 1],
                      int *okunan_satir);
static int  desenleri_oku(const char *dosya_adi, Desen **desenler);
static int  desen_ara(char resim[RESIM_SATIR][RESIM_SUTUN + 1],
                      int resim_satir,
                      const Desen *desen,
                      int *bulunan_satir,
                      int *bulunan_sutun);
static void sonuclari_yazdir(char resim[RESIM_SATIR][RESIM_SUTUN + 1],
                             int resim_satir,
                             const Desen *desenler,
                             int desen_sayisi);

int main(int argc, char *argv[]) {
    const char *resim_dosyasi = (argc >= 2) ? argv[1] : "resim.txt";
    const char *desen_dosyasi = (argc >= 3) ? argv[2] : "desenler.txt";

    char   resim[RESIM_SATIR][RESIM_SUTUN + 1];
    Desen *desenler = NULL;
    int    okunan_satir = 0;

    if (!resim_oku(resim_dosyasi, resim, &okunan_satir)) {
        return EXIT_FAILURE;
    }

    int desen_sayisi = desenleri_oku(desen_dosyasi, &desenler);
    if (desen_sayisi < 0) {
        return EXIT_FAILURE;
    }

    sonuclari_yazdir(resim, okunan_satir, desenler, desen_sayisi);

    free(desenler);
    return EXIT_SUCCESS;
}

/* Satir sonundaki '\r' ve '\n' karakterlerini guvenli sekilde kaldirir */
static void satir_sonu_temizle(char *satir) {
    size_t len = strlen(satir);
    while (len > 0 && (satir[len - 1] == '\n' || satir[len - 1] == '\r')) {
        satir[--len] = '\0';
    }
}

/* resim.txt dosyasini 25x80 karakter matrisine okur (eksik sutunlari boslukla tamamlar) */
static int resim_oku(const char *dosya_adi,
                     char resim[RESIM_SATIR][RESIM_SUTUN + 1],
                     int *okunan_satir) {
    FILE *dosya = fopen(dosya_adi, "r");
    if (dosya == NULL) {
        fprintf(stderr, "Hata: '%s' dosyasi acilamadi.\n", dosya_adi);
        return 0;
    }

    char tampon[SATIR_TAMPON];
    int  i = 0;

    while (i < RESIM_SATIR && fgets(tampon, sizeof(tampon), dosya) != NULL) {
        satir_sonu_temizle(tampon);
        size_t len = strlen(tampon);

        memset(resim[i], ' ', RESIM_SUTUN);
        size_t kopya = (len < RESIM_SUTUN) ? len : RESIM_SUTUN;
        memcpy(resim[i], tampon, kopya);
        resim[i][RESIM_SUTUN] = '\0';
        i++;
    }

    fclose(dosya);
    *okunan_satir = i;
    return 1;
}

/* desenler.txt dosyasindan desen sayisini ve her desenin matrisini okur */
static int desenleri_oku(const char *dosya_adi, Desen **desenler) {
    FILE *dosya = fopen(dosya_adi, "r");
    if (dosya == NULL) {
        fprintf(stderr, "Hata: '%s' dosyasi acilamadi.\n", dosya_adi);
        return -1;
    }

    char tampon[SATIR_TAMPON];
    int  desen_sayisi = 0;

    if (fgets(tampon, sizeof(tampon), dosya) == NULL ||
        sscanf(tampon, "%d", &desen_sayisi) != 1 ||
        desen_sayisi < 0) {
        fprintf(stderr, "Hata: '%s' dosyasinda gecersiz desen sayisi.\n", dosya_adi);
        fclose(dosya);
        return -1;
    }

    if (desen_sayisi == 0) {
        *desenler = NULL;
        fclose(dosya);
        return 0;
    }

    *desenler = (Desen *)calloc((size_t)desen_sayisi, sizeof(Desen));
    if (*desenler == NULL) {
        fprintf(stderr, "Hata: Desenler icin bellek ayrilamadi.\n");
        fclose(dosya);
        return -1;
    }

    for (int i = 0; i < desen_sayisi; i++) {
        if (fgets(tampon, sizeof(tampon), dosya) == NULL ||
            sscanf(tampon, "%d %d %d",
                   &(*desenler)[i].kod,
                   &(*desenler)[i].satir,
                   &(*desenler)[i].sutun) != 3) {
            fprintf(stderr, "Hata: %d. desen basligi okunamadi.\n", i + 1);
            free(*desenler);
            *desenler = NULL;
            fclose(dosya);
            return -1;
        }

        int d_satir = (*desenler)[i].satir;
        int d_sutun = (*desenler)[i].sutun;

        if (d_satir <= 0 || d_satir > MAX_DESEN_SATIR ||
            d_sutun <= 0 || d_sutun > MAX_DESEN_SUTUN) {
            fprintf(stderr, "Hata: %d kodlu desenin boyutlari (%dx%d) sinir disinda.\n",
                    (*desenler)[i].kod, d_satir, d_sutun);
            free(*desenler);
            *desenler = NULL;
            fclose(dosya);
            return -1;
        }

        for (int r = 0; r < d_satir; r++) {
            if (fgets(tampon, sizeof(tampon), dosya) == NULL) {
                fprintf(stderr, "Hata: %d kodlu desenin %d. satiri eksik.\n",
                        (*desenler)[i].kod, r + 1);
                free(*desenler);
                *desenler = NULL;
                fclose(dosya);
                return -1;
            }
            satir_sonu_temizle(tampon);
            size_t len = strlen(tampon);

            memset((*desenler)[i].veri[r], ' ', (size_t)d_sutun);
            size_t kopya = (len < (size_t)d_sutun) ? len : (size_t)d_sutun;
            memcpy((*desenler)[i].veri[r], tampon, kopya);
            (*desenler)[i].veri[r][d_sutun] = '\0';
        }
    }

    fclose(dosya);
    return desen_sayisi;
}

/*
 * Deseni resim icinde yukaridan asagiya, soldan saga tarar.
 * Desendeki bosluk (' ') karakteri zemin olarak kabul edilir (joker).
 * Ilk eslesen bolgenin sol-ust kosesini 1 tabanli (satir, sutun) olarak dondurur.
 */
static int desen_ara(char resim[RESIM_SATIR][RESIM_SUTUN + 1],
                     int resim_satir,
                     const Desen *desen,
                     int *bulunan_satir,
                     int *bulunan_sutun) {
    if (desen->satir > resim_satir || desen->sutun > RESIM_SUTUN) {
        return 0;
    }

    int son_satir = resim_satir - desen->satir;
    int son_sutun = RESIM_SUTUN - desen->sutun;

    for (int i = 0; i <= son_satir; i++) {
        for (int j = 0; j <= son_sutun; j++) {
            int eslesme = 1;
            for (int k = 0; k < desen->satir && eslesme; k++) {
                for (int l = 0; l < desen->sutun; l++) {
                    char hedef = desen->veri[k][l];
                    if (hedef != ' ' && resim[i + k][j + l] != hedef) {
                        eslesme = 0;
                        break;
                    }
                }
            }
            if (eslesme) {
                *bulunan_satir = i + 1;
                *bulunan_sutun = j + 1;
                return 1;
            }
        }
    }

    return 0;
}

/* Tum desenler icin arama sonuclarini tablo biciminde yazdirir */
static void sonuclari_yazdir(char resim[RESIM_SATIR][RESIM_SUTUN + 1],
                             int resim_satir,
                             const Desen *desenler,
                             int desen_sayisi) {
    printf("%-7s %s\n", "Kod", "Koordinatlar");
    printf("%-7s %s\n", "----", "------------");

    for (int i = 0; i < desen_sayisi; i++) {
        int satir = 0;
        int sutun = 0;
        if (desen_ara(resim, resim_satir, &desenler[i], &satir, &sutun)) {
            printf("%-7d (%d,%d)\n", desenler[i].kod, satir, sutun);
        } else {
            printf("%-7d Bulunamadi\n", desenler[i].kod);
        }
    }
}
