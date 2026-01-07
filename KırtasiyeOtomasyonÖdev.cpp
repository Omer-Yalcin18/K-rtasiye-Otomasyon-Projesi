#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include <stdlib.h>
#include <conio.h>
#include <stdio.h>

using namespace std;


struct urun {
    char ad[50];
    char tur[50]; 
    char kod[20];
    int s;        
    float f;      
};


void ekle();
void listele();
void bul();
void sil();
void duzenle();


urun u; 

int main() {
    char sec;
    char d; 

    do {
        system("cls");
        cout << "\n";
        cout << " *** KIRTASIYE SISTEMI *** " << endl;
        cout << " 1. Urun Ekle" << endl;
        cout << " 2. Listele" << endl;
        cout << " 3. Arama Yap" << endl;
        cout << " 4. Silme" << endl;
        cout << " 5. Duzenleme" << endl;
        cout << " Seciminiz: ";
        cin >> sec;

        switch(sec) {
            case '1': ekle(); break;
            case '2': listele(); break;
            case '3': bul(); break;
            case '4': sil(); break;
            case '5': duzenle(); break;
            default: cout << "Yanlis bastiniz!" << endl;
        }

        cout << "\nAna menu icin 'a', cikis icin 'c' basin: ";
        d = getche();
        
    } while(d == 'a' || d == 'A');

    return 0;
}

void ekle() {
    ofstream dosya("urunler.dat", ios::binary | ios::app);
    char cvp;
    
    do {
        cout << "\n--- Urun Ekleme ---" << endl;
        cout << "Urun Adi: "; cin >> u.ad;
        cout << "Turu (Kalem/Defter): "; cin >> u.tur;
        cout << "Barkod: "; cin >> u.kod;
        cout << "Stok Sayisi: "; cin >> u.s;
        cout << "Fiyati: "; cin >> u.f;
        
        dosya.write((char*)&u, sizeof(u));
        
        cout << "Baska ekleyecek misin? (e/h): ";
        cvp = getche();
        cout << endl;
    } while(cvp == 'e' || cvp == 'E');
    
    dosya.close();
    cout << "Kaydedildi." << endl;
}

void listele() {
    ifstream dosya("urunler.dat", ios::binary);
    
    dosya.seekg(0, ios::end);
    int sayi = dosya.tellg() / sizeof(u);
    cout << "\nToplam Kayit: " << sayi << endl;
    
    if(sayi > 0) {
        cout << "-----------------------------------" << endl;
        for(int i=0; i<sayi; i++) {
            dosya.seekg(i * sizeof(u));
            dosya.read((char*)&u, sizeof(u));
            
            cout << i+1 << "- " << u.ad << " " << u.tur << " (Stok: " << u.s << " Fiyat: " << u.f << " TL)" << endl; 
        }
    } else {
        cout << "Hic urun yok!" << endl;
    }
    dosya.close();
}

void bul() {
    ifstream dosya("urunler.dat", ios::binary);
    dosya.seekg(0, ios::end);
    int sayi = dosya.tellg() / sizeof(u);
    
    char aranankod[20];
    cout << "\nAranacak Barkod: ";
    cin >> aranankod;
    
    int sonuc = 0;
    
    for(int i=0; i<sayi; i++) {
        dosya.seekg(i * sizeof(u));
        dosya.read((char*)&u, sizeof(u));
        
        if(strcmp(u.kod, aranankod) == 0) {
            cout << "\nBULUNDU!" << endl;
            cout << "Ad: " << u.ad << endl;
            cout << "Tur: " << u.tur << endl;
            cout << "Fiyat: " << u.f << endl;
            cout << "Stok: " << u.s << endl;
            sonuc = 1;
        }
    }
    
    if(sonuc == 0) cout << "Boyle bir urun yok." << endl;
    dosya.close();
}

void sil() {
    char sil_kod[20];
    char secim;
    bool silindi = false; 
    ifstream oku("urunler.dat", ios::binary);
    oku.seekg(0, ios::end);
    int adet = oku.tellg() / sizeof(u);
    
    cout << "\nSilinecek Barkod: ";
    cin >> sil_kod;
    
    for(int i=0; i<adet; i++) {
        oku.seekg(i * sizeof(u));
        oku.read((char*)&u, sizeof(u));
        
        if(strcmp(u.kod, sil_kod) == 0) {
            cout << "Silinecek -> " << u.ad << " (Emin misin E/H): ";
            secim = getche();
            
            if(secim == 'h' || secim == 'H') {
                
                ofstream y("yedek.dat", ios::app | ios::binary);
                y.write((char*)&u, sizeof(u));
                y.close();
            }
            else {
                silindi = true; 
            }
        }
        else {
            
            ofstream y("yedek.dat", ios::app | ios::binary);
            y.write((char*)&u, sizeof(u));
            y.close();
        }
    }
    oku.close();
    
    if(silindi) {
        remove("urunler.dat");
        rename("yedek.dat", "urunler.dat");
        cout << "\nUrun silindi." << endl;
    } else {
        remove("yedek.dat");
        cout << "\nSilme yapilmadi." << endl;
    }
}

void duzenle() {
    char kod[20];
    bool var = false;
    
    ifstream oku("urunler.dat", ios::binary);
    oku.seekg(0, ios::end);
    int n = oku.tellg() / sizeof(u);
    
    cout << "\nDuzenlenecek Barkod: ";
    cin >> kod;
    
    for(int i=0; i<n; i++) {
        oku.seekg(i*sizeof(u));
        oku.read((char*)&u, sizeof(u));
        
        if(strcmp(u.kod, kod) == 0) {
            cout << "Bulunan: " << u.ad << endl;
            cout << "Duzenlemek istiyor musun? (e/h): ";
            char c = getche();
            
            if(c == 'e' || c == 'E') {
                var = true;
                ofstream y("yedek.dat", ios::app | ios::binary);
                
                cout << "\nYeni Ad: "; cin >> u.ad;
                cout << "Yeni Tur: "; cin >> u.tur;
                cout << "Yeni Kod: "; cin >> u.kod;
                cout << "Yeni Stok: "; cin >> u.s;
                cout << "Yeni Fiyat: "; cin >> u.f;
                
                y.write((char*)&u, sizeof(u));
                y.close();
            } else {
                ofstream y("yedek.dat", ios::app | ios::binary);
                y.write((char*)&u, sizeof(u));
                y.close();
            }
        } else {
            ofstream y("yedek.dat", ios::app | ios::binary);
            y.write((char*)&u, sizeof(u));
            y.close();
        }
    }
    oku.close();
    
    if(var) {
        remove("urunler.dat");
        rename("yedek.dat", "urunler.dat");
        cout << "\nDuzenlendi." << endl;
    } else {
        remove("yedek.dat");
        cout << "\nIslem yapilmadi." << endl;
    }
}

