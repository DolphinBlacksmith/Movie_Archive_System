#include <stdio.h>
#include <stdlib.h>
#include <string.h>  


struct Films {
    char Film_name[50];
    int Film_year;
    char Film_director[50];
    char Film_kind[30];
};


struct Films favoriteFilms[5]; 
int favoriteCount = 0; 


void displayFilms(struct Films film[], int count) {
    int i = 0;
    while (i < count) {
        printf("\nFilmin Adi: %s\n", film[i].Film_name);
        printf("Filmin Yili: %d\n", film[i].Film_year);
        printf("Filmin Yonetmeni: %s\n", film[i].Film_director);
        printf("Filmin Turu: %s\n", film[i].Film_kind);
        i++;
    }
}


void displayByDirector(struct Films film[], int count, char *director) {
    int i = 0;
    int found = 0;
    
    while (i < count) {
        
        if (strcmp(film[i].Film_director, director) == 0) {
            printf("\nFilmin Adi: %s\n", film[i].Film_name);
            printf("Filmin Yili: %d\n", film[i].Film_year);
            printf("Filmin Turu: %s\n", film[i].Film_kind);
            found = 1;
        }
        i++;
    }
    
    if (!found) {
        printf("\nBu yonetmene ait film bulunamadi.\n");
    }
}


void displayByKindAndYear(struct Films film[], int count, char *kind, int year) {
    int i = 0;
    int found = 0;

    
    while (i < count) {
       
        if (strcmp(film[i].Film_kind, kind) == 0 && film[i].Film_year == year) {
            printf("\nFilmin Adi: %s\n", film[i].Film_name);
            printf("Filmin Yonetmeni: %s\n", film[i].Film_director);
            printf("Filmin Turu: %s\n", film[i].Film_kind);
            found = 1;
        }
        i++;
    }

    if (!found) {
        printf("\nBu tur ve yil ile film bulunamadi.\n");
    }
}


void addFavorite(struct Films film[], int count) {
    int filmNumber;
    printf("\nFavori eklemek icin bir film numarasi giriniz (1-5): ");
    scanf("%d", &filmNumber);

    if (filmNumber >= 1 && filmNumber <= count) {
        favoriteFilms[favoriteCount] = film[filmNumber - 1]; 
        favoriteCount++;
        printf("\n%s filmi favorilere eklendi.\n", favoriteFilms[favoriteCount - 1].Film_name);
    } else {
        printf("\nGeçersiz film numarasi.\n");
    }
}


void displayFavorites() {
    if (favoriteCount == 0) {
        printf("\nFavori filmleriniz bulunmamaktadir.\n");
    } else {
        printf("\nFavori Filmler:\n");
        int i = 0;
        while (i < favoriteCount) {
            printf("\nFilmin Adi: %s\n", favoriteFilms[i].Film_name);
            printf("Filmin Yili: %d\n", favoriteFilms[i].Film_year);
            printf("Filmin Yonetmeni: %s\n", favoriteFilms[i].Film_director);
            printf("Filmin Turu: %s\n", favoriteFilms[i].Film_kind);
            i++;
        }
    }
}

int main() {
    struct Films film[5] = {
 	    {"Star Wars I", 1999, "George Lucas","Bilim Kurgu"},
        {"Toy Story I ", 1996, "John Lasseter", "Animasyon"},
        {"Cars", 2006, "John Lasseter", "Animasyon"},
        {"Avenger", 2012, "joss Whedon", "Aksiyon"},
        {"Veronica", 2017, "Paco Plaza", "Korku"}
    };

    int i = 5; // 5 adet film zaten kaydedilmis
    int input = 0;

    while (input != 7) {
        printf("\n\n** ###### Film Arsivi Sistemi #####**");
        printf("\n1. Tum Film Bilgilerini Goster \n");
        printf("2. Yonetmene Ait Filmleri Goster \n");
        printf("3. Tur ve Yil Ile Filmleri Goster \n");
        printf("4. Favori Film Ekle \n");
        printf("5. Favori Filmleri Goster \n");
        printf("6. Cikis  \n");

        printf("\n Lutfen secim yapiniz: ");
        scanf("%d", &input);

        switch (input) {
        case 1:
            // Film bilgilerini gösterme
            printf("\nFilmler:\n");
            displayFilms(film, i);
            break;

        case 2:
            // Yönetmene ait filmleri gösterme
            {
                char director[50];
                printf("Yonetmeni giriniz: ");
                // Bosluk içeren yönetmen adlarini düzgün almak için fgets kullaniyoruz.
                getchar(); // Önceki scanf ile kalan newline karakterini temizle
                fgets(director, 50, stdin);
                director[strcspn(director, "\n")] = 0;  // fgets ile gelen newline'i temizliyoruz

                printf("\n%s'ye ait filmler:\n", director);
                displayByDirector(film, i, director);
            }
            break;

        case 3:
            // Tür ve yila göre filmleri gösterme
            {
                char kind[30];
                int year;
                printf("Filmin turunu giriniz: ");
                // Bosluk içeren tür adlarini düzgün almak için fgets kullaniyoruz.
                getchar(); // Önceki scanf ile kalan newline karakterini temizle
                fgets(kind, 30, stdin);
                kind[strcspn(kind, "\n")] = 0;  // fgets ile gelen newline'i temizliyoruz
                
                printf("Filmin yilini giriniz: ");
                scanf("%d", &year);
                printf("\nTur: %s, Yil: %d'ye ait filmler:\n", kind, year);
                displayByKindAndYear(film, i, kind, year);
            }
            break;

        case 4:
            // Favori film ekleme.
            addFavorite(film, i);
            break;

        case 5:
            // Favori filmleri gösterme.
            displayFavorites();
            break;

        case 6:
            printf("Cikiyorsunuz...\n");
            exit(0);

        default:
            printf("Gecersiz bir secim yaptiniz!\n");
        }
    }

    return 0;
}


