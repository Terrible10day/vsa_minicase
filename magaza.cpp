#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <cstdlib>
using namespace std;

struct Mehsul {
    string ad;
    int qiymet;
    double reytinq;
    int sira;
};

// Her mehsulu goturub soldaki sirali hissede oz yerine qoyur
void insertionSort(vector<Mehsul>& a) {
    for (int i = 1; i < a.size(); i++) {
        Mehsul secilen = a[i];
        int j = i - 1;
        while (j >= 0 && a[j].qiymet > secilen.qiymet) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = secilen;
    }
}

// Iki sirali hisseni bir sirali hissede birlesdirir, beraber olanda soldakini goturur
void birlesdir(vector<Mehsul>& a, int sol, int orta, int sag) {
    vector<Mehsul> yeni;
    int i = sol;
    int j = orta + 1;
    while (i <= orta && j <= sag) {
        if (a[i].qiymet <= a[j].qiymet) {
            yeni.push_back(a[i]);
            i++;
        } else {
            yeni.push_back(a[j]);
            j++;
        }
    }
    while (i <= orta) {
        yeni.push_back(a[i]);
        i++;
    }
    while (j <= sag) {
        yeni.push_back(a[j]);
        j++;
    }
    for (int k = 0; k < yeni.size(); k++) {
        a[sol + k] = yeni[k];
    }
}

// Siyahini yariya bolur, her yarini siralayir ve birlesdirir
void mergeSort(vector<Mehsul>& a, int sol, int sag) {
    if (sol >= sag) {
        return;
    }
    int orta = (sol + sag) / 2;
    mergeSort(a, sol, orta);
    mergeSort(a, orta + 1, sag);
    birlesdir(a, sol, orta, sag);
}

// Pivotdan kicikleri sola, boyukleri saga kecirir, sonra hisseleri ayrica siralayir
void quickSort(vector<Mehsul>& a, int sol, int sag) {
    if (sol >= sag) {
        return;
    }
    int pivot = a[(sol + sag) / 2].qiymet;
    int i = sol;
    int j = sag;
    while (i <= j) {
        while (a[i].qiymet < pivot) {
            i++;
        }
        while (a[j].qiymet > pivot) {
            j--;
        }
        if (i <= j) {
            swap(a[i], a[j]);
            i++;
            j--;
        }
    }
    quickSort(a, sol, j);
    quickSort(a, i, sag);
}

// Ikili axtaris: qiymeti verilen ededden kicik olmayan ilk mehsulun yerini tapir
int ilkYer(vector<Mehsul>& a, int qiymet) {
    int sol = 0;
    int sag = a.size();
    while (sol < sag) {
        int orta = (sol + sag) / 2;
        if (a[orta].qiymet < qiymet) {
            sol = orta + 1;
        } else {
            sag = orta;
        }
    }
    return sol;
}

// Qiymeti enAz ile enCox arasinda olan mehsullari qaytarir
vector<Mehsul> araliqTap(vector<Mehsul>& a, int enAz, int enCox) {
    vector<Mehsul> netice;
    int bas = ilkYer(a, enAz);
    int son = ilkYer(a, enCox + 1);
    for (int i = bas; i < son; i++) {
        netice.push_back(a[i]);
    }
    return netice;
}

void goster(vector<Mehsul>& a) {
    for (int i = 0; i < a.size(); i++) {
        cout << a[i].qiymet << " AZN\t" << a[i].reytinq << "\t" << a[i].ad << endl;
    }
    cout << "Say: " << a.size() << endl;
}

bool siralidir(vector<Mehsul>& a) {
    for (int i = 1; i < a.size(); i++) {
        if (a[i - 1].qiymet > a[i].qiymet) {
            return false;
        }
    }
    return true;
}

// Eyni qiymetli mehsullarin evvelki sirasinin nece yerde pozuldugunu sayir
int pozulanSay(vector<Mehsul>& a) {
    int say = 0;
    for (int i = 1; i < a.size(); i++) {
        if (a[i - 1].qiymet == a[i].qiymet && a[i - 1].sira > a[i].sira) {
            say++;
        }
    }
    return say;
}

void yoxla(string ad, bool dogrudur) {
    if (dogrudur) {
        cout << "[KECDI] " << ad << endl;
    } else {
        cout << "[SEHV] " << ad << endl;
    }
}

void sortTesti(string ad, vector<int> qiymetler) {
    vector<Mehsul> a;
    for (int i = 0; i < qiymetler.size(); i++) {
        a.push_back({"Mehsul", qiymetler[i], 5.0, i});
    }
    vector<Mehsul> b = a;
    vector<Mehsul> c = a;
    insertionSort(a);
    mergeSort(b, 0, (int)b.size() - 1);
    quickSort(c, 0, (int)c.size() - 1);
    yoxla(ad + " - Insertion", siralidir(a) && pozulanSay(a) == 0);
    yoxla(ad + " - Merge", siralidir(b) && pozulanSay(b) == 0);
    yoxla(ad + " - Quick", siralidir(c));
}

// Alqoritmleri ferqli hallarda yoxlayir
void testler() {
    sortTesti("1. Bos siyahi", {});
    sortTesti("2. Tek element", {7});
    sortTesti("3. Tekrarlanan", {5, 2, 5, 1, 2, 5});
    sortTesti("4. Menfi ve sifir", {0, -4, 9, -1, 0});
    sortTesti("5. Artiq sirali", {1, 2, 3, 4, 5, 6});
    sortTesti("6. Ters sirali", {6, 5, 4, 3, 2, 1});

    vector<Mehsul> bos;
    vector<Mehsul> a = {{"A", 10, 5, 0}, {"B", 20, 5, 1}, {"C", 20, 5, 2}, {"D", 40, 5, 3}};
    yoxla("7. Araliq 20-40", araliqTap(a, 20, 40).size() == 3);
    yoxla("8. Araliqda mehsul yoxdur", araliqTap(a, 25, 30).size() == 0);
    yoxla("9. Bos siyahida axtaris", araliqTap(bos, 1, 9).size() == 0);
}

vector<Mehsul> yarat(int n, int nov) {
    vector<Mehsul> a;
    for (int i = 0; i < n; i++) {
        int qiymet = rand() % 20000;
        if (nov == 2) {
            qiymet = i / 5;
        }
        if (nov == 3) {
            qiymet = (n - i) / 5;
        }
        a.push_back({"Mehsul", qiymet, 5.0, i});
    }
    return a;
}

double vaxtOlc(vector<Mehsul> a, int alqoritm) {
    auto evvel = chrono::steady_clock::now();
    if (alqoritm == 1) {
        insertionSort(a);
    } else if (alqoritm == 2) {
        mergeSort(a, 0, (int)a.size() - 1);
    } else {
        quickSort(a, 0, (int)a.size() - 1);
    }
    auto sonra = chrono::steady_clock::now();
    cout << "\t" << pozulanSay(a);
    return chrono::duration<double, milli>(sonra - evvel).count();
}

// Uc alqoritmin vaxtini ferqli N ve girisler ucun olcur
void suretOlc() {
    int olculer[3] = {1000, 10000, 100000};
    string girisler[3] = {"tesadufi", "artan", "azalan"};
    string adlar[3] = {"Insertion", "Merge", "Quick"};
    cout << "N\tGiris\t\tAlqoritm\tPozulan\tVaxt(ms)" << endl;
    for (int n : olculer) {
        for (int g = 0; g < 3; g++) {
            vector<Mehsul> a = yarat(n, g + 1);
            for (int s = 0; s < 3; s++) {
                cout << n << "\t" << girisler[g] << "  \t" << adlar[s];
                double ms = vaxtOlc(a, s + 1);
                cout << "\t" << ms << endl;
            }
        }
    }
}

void mehsulElaveEt(vector<Mehsul>& a) {
    Mehsul yeni;
    cout << "Ad: ";
    cin.ignore(1000, '\n');
    getline(cin, yeni.ad);
    cout << "Qiymet (AZN): ";
    cin >> yeni.qiymet;
    cout << "Reytinq (1-5): ";
    cin >> yeni.reytinq;
    if (!cin || yeni.qiymet < 0 || yeni.reytinq < 1 || yeni.reytinq > 5) {
        cout << "Melumat yanlisdir." << endl;
        return;
    }
    int yer = 0;
    while (yer < a.size() && a[yer].reytinq >= yeni.reytinq) {
        yer++;
    }
    a.insert(a.begin() + yer, yeni);
    for (int i = 0; i < a.size(); i++) {
        a[i].sira = i;
    }
    cout << "Elave olundu." << endl;
}

void menyu() {
    cout << "\n1) Mehsullari goster" << endl;
    cout << "2) Insertion Sort" << endl;
    cout << "3) Merge Sort" << endl;
    cout << "4) Quick Sort" << endl;
    cout << "5) Qiymet araliginda axtar" << endl;
    cout << "6) Mehsul elave et" << endl;
    cout << "7) Testler" << endl;
    cout << "8) Sureti olc" << endl;
    cout << "0) Cixis" << endl;
    cout << "Secim: ";
}

int main() {
    vector<Mehsul> mehsullar = {
        {"Oyun sicani", 50, 4.9, 0},
        {"Klaviatura", 119, 4.8, 1},
        {"Mikrofon", 80, 4.8, 2},
        {"Qulaqciq", 50, 4.7, 3},
        {"Yaddas karti", 25, 4.7, 4},
        {"Mousepad", 13, 4.6, 5},
        {"Kolonka", 80, 4.6, 6},
        {"USB kabel", 9, 4.5, 7},
        {"Powerbank", 50, 4.4, 8},
        {"LED lampa", 25, 4.3, 9},
        {"Telefon qabi", 13, 4.1, 10},
        {"Veb-kamera", 80, 3.9, 11}
    };
    int secim = -1;

    while (secim != 0) {
        menyu();
        cin >> secim;
        if (cin.eof()) {
            break;
        }
        if (!cin) {
            cin.clear();
            cin.ignore(1000, '\n');
            secim = -1;
            continue;
        }

        vector<Mehsul> a = mehsullar;
        int son = (int)a.size() - 1;

        if (secim == 1) {
            goster(a);
        } else if (secim == 2) {
            insertionSort(a);
            goster(a);
            cout << "Reytinq sirasi pozulan yer: " << pozulanSay(a) << endl;
        } else if (secim == 3) {
            mergeSort(a, 0, son);
            goster(a);
            cout << "Reytinq sirasi pozulan yer: " << pozulanSay(a) << endl;
        } else if (secim == 4) {
            quickSort(a, 0, son);
            goster(a);
            cout << "Reytinq sirasi pozulan yer: " << pozulanSay(a) << endl;
        } else if (secim == 5) {
            int enAz, enCox;
            cout << "En az ve en cox qiymet: ";
            cin >> enAz >> enCox;
            mergeSort(a, 0, son);
            vector<Mehsul> tapilan = araliqTap(a, enAz, enCox);
            goster(tapilan);
        } else if (secim == 6) {
            mehsulElaveEt(mehsullar);
        } else if (secim == 7) {
            testler();
        } else if (secim == 8) {
            suretOlc();
        }
    }
    return 0;
}
