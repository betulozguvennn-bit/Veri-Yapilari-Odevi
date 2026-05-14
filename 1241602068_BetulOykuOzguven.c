// 1241602068 Betül Öykü Özgüven
// Veri Yapýlarý Ödevi - Baðlý Listeler ile Toplama


#include <stdio.h>
#include <stdlib.h>

typedef struct Dugum {
    int basamak;
    struct Dugum* sonraki;
} Dugum;

// burada yeni dugum yapýyoruz
Dugum* yeniDugum(int b) {
    Dugum* d = (Dugum*)malloc(sizeof(Dugum));
    d->basamak = b;
    d->sonraki = NULL;
    return d;
}

// sayiyi once diziye alýp sonra listeliyorum
Dugum* listeyeCevir(int sayi) {
    if (sayi == 0) return yeniDugum(0);

    int basamaklar[20];
    int adet = 0;

    while (sayi > 0) {
        basamaklar[adet++] = sayi % 10;
        sayi /= 10;
    }

    Dugum* bas = NULL;
    Dugum* son = NULL;
    int i;
	for ( i=0; i < adet; i++) {
        Dugum* d = yeniDugum(basamaklar[i]);
        if (!bas) bas = son = d;
        else {
            son->sonraki = d;
            son = d;
        }
    }
    return bas;
}

// iki listeyi topla
Dugum* topla(Dugum* l1, Dugum* l2) {
    Dugum* sonuc = NULL;
    Dugum* son = NULL;
    int elde = 0;

    while (l1 || l2 || elde) {
        int t = elde;
        if (l1) { t += l1->basamak; l1 = l1->sonraki; }
        if (l2) { t += l2->basamak; l2 = l2->sonraki; }
        elde = t / 10;

        Dugum* d = yeniDugum(t % 10);
        if (!sonuc) sonuc = son = d;
        else { son->sonraki = d; son = d; }
    }
    return sonuc;
}

void yazdir(Dugum* bas) {
    while (bas) {
        printf("%d", bas->basamak);
        if (bas->sonraki) printf(" -> ");
        bas = bas->sonraki;
    }
    printf("\n");
}

void temizle(Dugum* bas) {
    while (bas) {
        Dugum* tmp = bas;
        bas = bas->sonraki;
        free(tmp);
    }
}

int main() {
    // 617 + 295
    Dugum* s1 = listeyeCevir(617);
    Dugum* s2 = listeyeCevir(295);

    printf("Sayi 1: "); yazdir(s1);
    printf("Sayi 2: "); yazdir(s2);

    Dugum* t = topla(s1, s2);
    printf("Toplam: "); yazdir(t);

    // cikti:
    // Sayi 1: 7 -> 1 -> 6
    // Sayi 2: 5 -> 9 -> 2
    // Toplam: 2 -> 1 -> 9

    // emin olmak adýna farklý sayilarla test ediyorum: 482 + 79
    Dugum* a = listeyeCevir(482);
    Dugum* b = listeyeCevir(79);
    printf("\nEk test: "); yazdir(a);
    printf("Ek test: "); yazdir(b);
    Dugum* t2 = topla(a, b);
    printf("Toplam: "); yazdir(t2);

    temizle(s1); temizle(s2); temizle(t);
    temizle(a); temizle(b); temizle(t2);

    return 0;
}
