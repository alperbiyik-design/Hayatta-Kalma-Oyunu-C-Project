#include <stdio.h>
#include <stdlib.h> // Rand ve srand icin
#include <time.h>   // Rastgele sayi uretimi icin

int main() {
    // --- DEGISKEN TANIMLAMA BOLUMU (En Basa Tasindi) ---
    // Dev-C++ hata vermemesi icin tum degiskenler burada tanimlanmalidir.
    
    // Durum Degiskenleri
    int saglik = 100;
    int enerji = 100;
    int yemekSayisi = 0;
    int siginakVarMi = 0; // 0: Yok, 1: Var
    char komut;

    // Dongu ve islem degiskenleri
    int i;              // For dongusu icin sayac
    int sans;           // Sans hesaplamalari icin
    int hasar;          // Hasar hesaplamasi icin
    int girilenSifre;   // Sifre bolumu icin

    // Rastgele sayi uretimini zamana gore baslat
    srand(time(NULL));

    printf("--- KARAKTER TABANLI HAYATTA KALMA SIMULATORU ---\n");
    printf("Komutlar: [A]vlan, [S]iginak, [E]nvanter, [R]est(Dinlen), [F]Tehlike, [P]Bulmaca, [X]Cikis\n");

    // Oyun Dongusu (DO-WHILE - Ana Dongu)
    do {
        printf("\nKomut Giriniz: ");
        scanf(" %c", &komut); // Bosluk karakteri enter sorununu cozer

        // Kucuk harf girilirse buyuge cevirelim
        if(komut >= 'a' && komut <= 'z') {
            komut = komut - 32;
        }

        // 1. Komut Sistemi (SWITCH-CASE Zorunlu)
        switch (komut) {
            case 'A': // Avlan
                if (enerji > 10) {
                    enerji -= 15; // Enerji kaybi
                    printf("Avlanmaya ciktin... Enerji harcandi.\n");
                    
                    // Sans hesaplama
                    sans = rand() % 100;
                    if (sans > 50) { // %50 sansla yemek bul
                        yemekSayisi++;
                        printf("Basarili! Bir yemek buldun.\n");
                    } else {
                        // Basarisiz olma veya yaralanma durumu
                        if (sans < 20) { // %20 sansla yaralan
                            saglik -= 10;
                            printf("Dikkat! Avlanirken yaralandin (-10 Saglik).\n");
                        } else {
                            printf("Hicbir sey bulamadin.\n");
                        }
                    }
                } else {
                    printf("Avlanmak icin yeterli enerjin yok! Dinlenmelisin.\n");
                }
                break;

            case 'S': // Siginak Ara
                if (siginakVarMi == 0) {
                    enerji -= 10;
                    // Mantiksal operator kullanimi
                    if ((rand() % 100) > 60) { // %40 sans
                        siginakVarMi = 1;
                        printf("Harika! Guvenli bir siginak buldun.\n");
                    } else {
                        printf("Siginak bulunamadi, aramaya devam et.\n");
                    }
                } else {
                    printf("Zaten bir siginagin var!\n");
                }
                break;

            case 'E': // Envanter Goruntule
                printf("\n--- DURUM RAPORU ---\n");
                printf("Saglik: %d\n", saglik);
                printf("Enerji: %d\n", enerji);
                printf("Yemek : %d\n", yemekSayisi);
                // Ternary operator (? :) kullanýmý
                printf("Siginak: %s\n", siginakVarMi ? "VAR" : "YOK");
                printf("--------------------\n");
                break;

            case 'R': // Dinlen
                if (siginakVarMi) {
                    enerji += 20;
                    saglik += 10;
                    printf("Siginakta guvende uyudun. Enerji ve Saglik artti.\n");
                } else {
                    enerji += 10;
                    printf("Disarida dinlendin. Enerji biraz artti ama tehlikelere aciksin.\n");
                }
                // Sinirlari kontrol et (100'u gecmesin)
                if(enerji > 100) enerji = 100;
                if(saglik > 100) saglik = 100;
                break;

            case 'F': // Tehlike Dalgasi (FOR Dongusu Zorunlu)
                printf("TEHLIKE DALGASI BASLIYOR!\n");
                
                // For dongusunde 'int i' yerine yukarida tanimladigimiz 'i'yi kullaniyoruz
                for (i = 1; i <= 5; i++) {
                    printf("Dalga %d geliyor...\n", i);
                    
                    // Her dongude rastgele bir olay
                    hasar = rand() % 5; // 0 ile 4 arasi hasar
                    
                    if (siginakVarMi) {
                        hasar = 0; // Siginak varsa hasar alma
                        printf(" -> Siginaktasin, dalga sana zarar vermedi.\n");
                    } else {
                        saglik -= hasar;
                        printf(" -> Hasar aldin! -%d Saglik\n", hasar);
                    }
                    
                    // Oyun biterse donguyu kir
                    if(saglik <= 0) {
                        printf("Oldun...\n");
                        break;
                    }
                }
                printf("Tehlike dalgasi sona erdi.\n");
                break;

            case 'P': // Sifreli Ilerleme (DO-WHILE Zorunlu)
                printf("Karsina kilitli bir kapi cikti. Sifreyi cozmelisin (Sifre: 1234)\n");
                
                // 3. Donguler: DO-WHILE Dongusu (Dogru girene kadar)
                do {
                    printf("Sifreyi giriniz: ");
                    scanf("%d", &girilenSifre);
                    
                    if (girilenSifre != 1234) {
                        printf("Hatali sifre! Tekrar dene.\n");
                        enerji -= 5; // Yanlis deneme enerji gotursun
                    }
                    
                    // Enerji biterse döngüden çýkmak için kontrol
                    if (enerji <= 0) break;

                } while (girilenSifre != 1234);

                if (enerji > 0 && girilenSifre == 1234) {
                    printf("Kapi acildi! Odul olarak yemek kazandin.\n");
                    yemekSayisi += 2;
                } else {
                    printf("Enerjin bitti veya basarisiz oldun, kapiyi acamadin.\n");
                }
                break;

            case 'X': // Cikis
                printf("Simulasyondan cikiliyor...\n");
                break;

            default:
                printf("Gecersiz komut! Listeden bir komut seciniz.\n");
        }

        // Oyun Bitis Kontrolu
        if (saglik <= 0) {
            printf("\n--- OYUN BITTI: HAYATTA KALAMADIN ---\n");
            break; // Ana donguyu kirar
        } else if (enerji <= 0 && komut != 'X') {
            printf("\n--- OYUN BITTI: ENERJIN TUKENDI ---\n");
            break;
        }

    } while (komut != 'X');

    return 0;
}
