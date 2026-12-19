#include <bits/stdc++.h>
using namespace std;

struct Musteri {
    string ad;
    string derman;
    Musteri* next;
};

Musteri* head = nullptr;
Musteri* t = nullptr;

void novbeyeQosul(string ad, string derman) {
    Musteri* newNode = new Musteri;
    newNode->ad = ad;
    newNode->derman = derman;
    newNode->next = nullptr;

    if (head == nullptr) {
        head = newNode;
        t = newNode;
    } else {
        t->next = newNode;
        t = newNode;
    }
    cout << ad << " novbeye elave olundu\n";
}

void dermanVer() {
    if (head == nullptr) {
        cout << "Novbe bosdur!\n";
        return;
    }
    Musteri* sil = head;
    cout << sil->ad << " -> " << sil->derman << " verildi\n";

    head = head->next;
    if (head == nullptr) {
        t = nullptr;
    }
    delete sil;
}

void hamiyaBax() {
    if (head == nullptr) {
        cout << "Novbe bosdur!\n";
        return;
    }
    Musteri* temp = head;
    int sira = 1;
    while (temp != nullptr) {
        cout << sira << ". " << temp->ad << " (" << temp->derman << ")\n";
        temp = temp->next;
        sira++;
    }
}

void aptek() {
    int secim;
    string ad, derman;

    do {
        cout << "\n--- APTEK NOVBESI ---\n";
        cout << "1. Novbeye qosul\n";
        cout << "2. Derman ver ve novbeden cixar\n";
        cout << "3. Novbeye bax\n";
        cout << "0. Cixis\n";
        cout << "Secim: ";
        if (!(cin >> secim)) {
            cin.clear();
            cin.ignore(1000, '\n');
            secim = -1;
            cout << "Yanlis secim!\n";
            continue;
        }
        cin.ignore();

        if (secim == 1) {
            cout << "Musterinin adi: ";
            getline(cin, ad);
            cout << "Derman adi: ";
            getline(cin, derman);
            novbeyeQosul(ad, derman);
        } else if (secim == 2) {
            dermanVer();
        } else if (secim == 3) {
            hamiyaBax();
        } else if (secim != 0) {
            cout << "Yanlis secim!\n";
        }
    } while (secim != 0);
}

struct Sernisin {
    string ad;
    int yas;
    Sernisin* next;
};

Sernisin* headY = nullptr;
Sernisin* tY = nullptr;

Sernisin* headA = nullptr;
Sernisin* tA = nullptr;

void elaveEt(Sernisin*& head, Sernisin*& t, Sernisin* newNode) {
    if (head == nullptr) {
        head = newNode;
        t = newNode;
    } else {
        t->next = newNode;
        t = newNode;
    }
}

void cixar(Sernisin*& head, Sernisin*& t) {
    Sernisin* sil = head;
    cout << sil->ad << " (" << sil->yas << " yas) avtobusa mindi\n";

    head = head->next;
    if (head == nullptr) {
        t = nullptr;
    }
    delete sil;
}

void novbeniYaz(Sernisin* head) {
    if (head == nullptr) {
        cout << "  (bosdur)\n";
        return;
    }
    Sernisin* temp = head;
    int sira = 1;
    while (temp != nullptr) {
        cout << "  " << sira << ". " << temp->ad << " (" << temp->yas << " yas)\n";
        temp = temp->next;
        sira++;
    }
}

void dayanacagaGel(string ad, int yas) {
    Sernisin* newNode = new Sernisin;
    newNode->ad = ad;
    newNode->yas = yas;
    newNode->next = nullptr;

    if (yas > 65) {
        elaveEt(headY, tY, newNode);
        cout << ad << " yaslilar novbesine elave olundu\n";
    } else {
        elaveEt(headA, tA, newNode);
        cout << ad << " adi novbeye elave olundu\n";
    }
}

void avtobusaMin() {
    if (headY != nullptr) {
        cixar(headY, tY);
    } else if (headA != nullptr) {
        cixar(headA, tA);
    } else {
        cout << "Dayanacaqda sernisin yoxdur!\n";
    }
}

void dayanacagaBax() {
    cout << "Yaslilar novbesi (prioritet):\n";
    novbeniYaz(headY);
    cout << "Adi novbe:\n";
    novbeniYaz(headA);
}

void avtobus() {
    int secim, yas;
    string ad;

    do {
        cout << "\n--- AVTOBUS DAYANACAGI ---\n";
        cout << "1. Novbeye qosul\n";
        cout << "2. Avtobusa min\n";
        cout << "3. Novbeye bax\n";
        cout << "0. Cixis\n";
        cout << "Secim: ";
        if (!(cin >> secim)) {
            cin.clear();
            cin.ignore(1000, '\n');
            secim = -1;
            cout << "Yanlis secim!\n";
            continue;
        }
        cin.ignore();

        if (secim == 1) {
            cout << "Sernisinin adi: ";
            getline(cin, ad);
            cout << "Yasi: ";
            cin >> yas;
            cin.ignore();
            dayanacagaGel(ad, yas);
        } else if (secim == 2) {
            avtobusaMin();
        } else if (secim == 3) {
            dayanacagaBax();
        } else if (secim != 0) {
            cout << "Yanlis secim!\n";
        }
    } while (secim != 0);
}

int main() {
    int secim = -1;
    while (secim != 0) {
        cout << "\n=== LAB 3 ===\n";
        cout << "1. Aptek novbesi\n";
        cout << "2. Avtobus dayanacagi\n";
        cout << "0. Cixis\n";
        cout << "Secim: ";
        if (!(cin >> secim)) {
            if (cin.eof()) {
                break;
            }
            cin.clear();
            cin.ignore(1000, '\n');
            secim = -1;
        }

        if (secim == 1) {
            aptek();
        } else if (secim == 2) {
            avtobus();
        } else if (secim != 0) {
            cout << "Yanlis secim!\n";
        }
    }
    return 0;
}
