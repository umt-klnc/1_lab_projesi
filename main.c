#include <stdio.h>

int dosyaOku(int sicil[], char ad[][30], char soyad[][30], int satis[]) {
    int personelSayisi = 0;
    FILE *dosya = fopen("yillik.dat", "r");
    if (dosya == NULL) {
        printf("dosya bulunamadi veya acilamadi");
        return -1; // '-1' hata olursa hatayi main fonksiyonuna gonderiyor
    }
    //- FILE *dosya -> Açılmış dosyayla işlem yapmamızı sağlayan dosya pointer'ı.
    // fopen() -> Dosyayı açar
   // "yillik.dat" -> Dosyanın adı
    // "r" -> Okuma modu (read)

    while (personelSayisi<50 && fscanf(dosya, "%d %29s %29s %d",
            &sicil[personelSayisi], ad[personelSayisi], soyad[personelSayisi], &satis[personelSayisi]) == 4) {
        // '==4' kisi basi 4 bilgi kaydettigi icin & [personelSayisi] dizinin hangi elemanina veri kaydedecegini gosteriyor
        personelSayisi++;
    }

    for (int i = 0; i < personelSayisi; i++) {
        printf("%d %s %s %d\n", sicil[i], ad[i], soyad[i], satis[i]);
    }
    fclose(dosya);
    return personelSayisi;
}

int enYuksekBul(int satis[], int personelSayisi) {
    int enYuksek = satis[0];
    if (personelSayisi > 0) {
        for (int i = 0; i < personelSayisi; i++) {
            if (satis[i]>enYuksek) {
                enYuksek = satis[i];
            }
        }
        printf("\nen yuksek satis: %d\n", enYuksek);
    }
    return enYuksek;
}

int dosyaCikti(int personelSayisi, int sicil[], char ad[][30], char soyad[][30], int satis[], int enYuksek) {
    int eksikSatis;
    FILE *cikti = fopen("satislar.dat", "w");//'w' yazma modu dosyaya yazdirmak icin
    if (cikti == NULL) {
        printf ("cikti dosyasi olusturulamadi");
        return 1;
    }
    for (int i = 0; i<personelSayisi; i++) {
        eksikSatis = enYuksek - satis[i];
        printf("%d %s %s %d\n", sicil[i], ad[i], soyad[i], eksikSatis);
        fprintf(cikti, "%d %s %s %d\n", sicil[i], ad[i], soyad[i], eksikSatis);
    }
    fclose(cikti);
    return 0;
}

int main(void) {
    int sicil[50];
    char ad[50][30]; // ad ve soyad kisminda iki boyutlu yapmamin sebebi
    char soyad[50][30]; //en fazla 29 karakterlik isim saklayabiliriz. Son karakter \0 icin ayrilir.
    int satis[50];
    int personelSayisi;
    int enYuksek;

    personelSayisi = dosyaOku(sicil, ad, soyad, satis);
    if (personelSayisi == -1) {
        return 1;//programin hatadan sonlandigini bilmek icin '1'
    }
    enYuksek = enYuksekBul(satis, personelSayisi);
    int sonuc = dosyaCikti(personelSayisi, sicil, ad, soyad,
                       satis, enYuksek);

    return 0;
}
