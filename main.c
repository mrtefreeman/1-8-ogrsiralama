#include <stdio.h>

#define MEVCUT 27

struct Ogrenci {
    char no[20];
    char ad[20];
    char soyad[20];
    int devam;
};

//Prototipler

void ekle(struct Ogrenci ogr[], int n);
void sirala(struct Ogrenci ogr[], int n);
void yazdir(struct Ogrenci ogr[], int n);
void yazdirKontrol(struct Ogrenci ogr[], int n);

//Main

int main() {

    struct Ogrenci ogr[MEVCUT];
    ekle(ogr, MEVCUT);
    yazdirKontrol(ogr, MEVCUT);
    printf("\n");
    sirala(ogr, MEVCUT);
    yazdirKontrol(ogr, MEVCUT);
    yazdir(ogr, MEVCUT);
    printf("\n");

}

//Fonksiyonlar
//
//Ekle
void ekle(struct Ogrenci ogr[], int n) {

    FILE *d = fopen("devam.txt", "r");
    for (int i = 0; i < n; i++) {
        fscanf(d, "%s %s %s %d", ogr[i].no, ogr[i].soyad, ogr[i].ad, &ogr[i].devam);
    }
    fclose(d);
}

//Sırala
void sirala(struct Ogrenci ogr[], int n) {

    struct Ogrenci t;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n - 1; j++) {
            if (ogr[j].devam < ogr[j+1].devam) {
                t = ogr[j]; //Bubble Sort
                ogr[j] = ogr[j+1];
                ogr[j+1] = t;
            }
        }
    }
}

//Dosyaya yazdır
void yazdir(struct Ogrenci ogr[], int n) {

    FILE *d = fopen("sirali.txt", "w");
    for (int i = 0; i < n; i++) {
        fprintf(d,"%s %s %s %d\n", ogr[i].no, ogr[i].soyad, ogr[i].ad, ogr[i].devam);
    }
    fclose(d);
}

//Liste doğru aktarıldı mı diye kontrol etmek için yazdır
void yazdirKontrol(struct Ogrenci ogr[], int n) {

    for (int i = 0; i < n; i++) {
        printf("%s %s %s %d\n", ogr[i].no, ogr[i].soyad, ogr[i].ad, ogr[i].devam);
    }
}

