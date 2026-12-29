#include <stdio.h>
#include <stdlib.h> //Bu kütüphaneyi "exit" fonksiyonunu kullanmak için açtık.

#define MEVCUT 27

struct Ogrenci { //Ödevde istendiği formatta bir structure tanımı.
    char no[20];
    char ad[20];
    char soyad[20];
    int devam;
};

//Main fonksiyonundan önce bir sürü kod olmasın ve temiz gözüksün diye burda prototip tanımladık.
//Görüldüğü üzere bütün fonksiyonlar argüman olarak Ogrenci yapısı altında tanımlanmış bir dizi almaktadır. Çünkü yapacağımız bütün işlemler bu öğrenci dizisi üzerinden ilerleyecek.
void ekle(struct Ogrenci ogr[], int n);
void sirala(struct Ogrenci ogr[], int n);
void yazdir(struct Ogrenci ogr[], int n);
void listeKontrol(struct Ogrenci ogr[], int n); //Ödevden bağımsız olarak "ekle" ve "yazdir" fonksiyonunun doğru çalışıp çalışmadığını çıktı olarak görmek için bi fonksiyon yazdım. (Baya da işe yaradı :D)

//Main

int main() {

    struct Ogrenci ogr[MEVCUT]; //Önce struct'ı main içerisinde tanımlama
    ekle(ogr, MEVCUT); //Dosyadan koda dizi aktarma
    listeKontrol(ogr, MEVCUT); //Doğru akratırldı mı diye kontrol etmek için ekrana yazdırma
    printf("\n");
    sirala(ogr, MEVCUT); //Büyükten küçüğe sıralama
    listeKontrol(ogr, MEVCUT); //Doğru sıraladı mı diye kontrol etmek için ekrana yazdırma
    yazdir(ogr, MEVCUT); //Sıralı listeyi dosyaya yazdırma
    printf("\n");

}

//Fonksiyonlar
//
//devam.txt içerisinden yapı dizisi kopyalayıp kodun içine aktarmak için "ekle" adlı fonskiyon.
void ekle(struct Ogrenci ogr[], int n) {

    FILE *d = fopen("devam.txt", "r"); //fopen ile "devam.txt"i açmak istediğimizi belirtip sonra "r" yani read modunda açıyoruz. Böylece satır satır okuyabileceğiz.
    if (d == NULL) {
        printf("devam.txt acilamadi");
        exit(1);
    }
    for (int i = 0; i < n; i++) {
        fscanf(d, "%s %s %s %d", ogr[i].no, ogr[i].soyad, ogr[i].ad, &ogr[i].devam); //fscanf kullanarak dosyadan veri alıyoruz ve sıra sıra for döngüsü sayesinde yapı dizisinin içine aktarıyoruz.
    }
    fclose(d);
}

//Bubble sort kullanarak devamsızlık sırasına göre büyükten küçüğe öğrencileri sıralıyoruz.
void sirala(struct Ogrenci ogr[], int n) {

    struct Ogrenci t; //Bubble Sortta yer değiştirme yapacağımız için geçici bir Ogrenci struct'ı tanımlıyoruz.
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n - 1 - i; j++) { //j < n - 1 kullanmamızın sebebi her elemandan sonraki elemana bakarak sıralama yapmamız. Sondaki elemanın sonrasında bir eleman olmadığı için eleman sayısından 1 çıkartıyoruz.
            if (ogr[j].devam < ogr[j+1].devam) { /* Burdan sonrası bubble sort'a ait. Küçüktür işareti kullanılmasının sebebi "eğer n. eleman (n+1). elemandan küçükse ikisini yer değiştir" demek için.
                Bu yolla küçük olanları dizinin sonuna büyük olanlarıysa dizinin başına getirerek büyükten küçüğe sıralama yapmış oluruz */
                t = ogr[j];
                ogr[j] = ogr[j+1];
                ogr[j+1] = t;
            }
        }
    }
}

//sirali.txt adlı dosyaya yazdırma fonksiyonu.
void yazdir(struct Ogrenci ogr[], int n) {

    FILE *d = fopen("sirali.txt", "w"); //önce açacağımız dosya olan  "sirali.txt"i belirtip sontasında "w" yani write modunda dosyayı açıyoruz çünkü içerisine veri yazacağız.
    if (d == NULL) {
        printf("sirali.txt acilamadi");
        exit(1);
    }
    for (int i = 0; i < n; i++) {
        fprintf(d,"%s %s %s %d\n", ogr[i].no, ogr[i].soyad, ogr[i].ad, ogr[i].devam);
    }
    fclose(d);
}

//Liste doğru aktarıldı mı diye kontrol etmek için yapı dizisini ekrana yazdırma
void listeKontrol(struct Ogrenci ogr[], int n) { //Soruyla herhangi bir alakası yok sadece ödevi hazırlarken liste doğru aktarıldı mı aktarılmadı mı kontrol etmem için bir fonksiyon yazdım.

    for (int i = 0; i < n; i++) {
        printf("%s %s %s %d\n", ogr[i].no, ogr[i].soyad, ogr[i].ad, ogr[i].devam);
    }
}
