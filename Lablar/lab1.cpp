#include <bits/stdc++.h>
using namespace std;

void matrisTranspoz() {
    int n, m;
    // Sətir və sütun sayının daxil edilməsi
    cout << "setir ve sutun sayini daxil edin: ";
    cin >> n;
    cin >> m;
    // Massivlərin yaradilmasi
    vector<vector<int>> mv(n, vector<int>(m));
    vector<vector<int>> mvT(m, vector<int>(n));
    // Matrisin elementlərinin daxil edilməsi
    cout << "matrisin elementlerini daxil edin:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> mv[i][j];
        }
    }

    // transopse hesablanmasi
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            mvT[j][i] =mv[i][j];
        }
    }

    // transpose edilmiş matrisin ekrana cixarilmasi
    cout << " transpose edilmis matris \n";
    for (int j = 0; j < m; j++) {
        for (int i = 0; i < n; i++) {
            cout << mvT[j][i] << " ";
        }
        cout << endl;
    }
}

void matrisCemi() {

    int n, m;

    // Sətir və sütun sayının daxil edilməsi
    cout << "setir ve sutun sayini daxil edin: ";
    cin >> n;
    cin >> m;

    // Massivlərin yaradılması
    vector<vector<int>> mv1(n, vector<int>(m));
    vector<vector<int>> mv2(n, vector<int>(m));
    vector<vector<int>> mv3(n, vector<int>(m));

    // Matrisin elementlərinin daxil edilməsi
    cout << "1 ci matrisin elementlerini daxil edin:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> mv1[i][j];
        }
    }
    cout << "2 ci matrisin elementlerini daxil edin:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> mv2[i][j];
        }
    }

    //  matrisin hesablanması
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            mv3[i][j] =mv1[i][j]+mv2[i][j];
        }
    }

    // topladiqdan sonra matrisi ekrana cap edirik
    cout << " son matris \n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cout << mv3[i][j] << " ";
        }
        cout << endl;
    }
}

void determinant() {

    int n, m;

    // Sətir və sütun sayının daxil edilməsi
    cout << "setir ve sutun sayini daxil edin: ";
    cin >> n;
    cin >> m;
    if (n != m || (n != 2 && n != 3)) {
        cout << "Yalniz 2x2 ve 3x3 matris olar.\n";
        return;
    }

    // Massivlərin yaradılması
    vector<vector<int>> mv(n, vector<int>(m));

    // Matrisin elementlərinin daxil edilməsi
    cout << "matrisi elementlerini daxil edin:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> mv[i][j];
        }
    }

    //  matrisin hesablanması
    int det = 0;

    if (n == 2) {
        det = mv[0][0] * mv[1][1] - mv[0][1] * mv[1][0];
    } else {
        int plus = 0, minus = 0;
        for (int i = 0; i < 3; i++) {
            plus  += mv[0][i] * mv[1][(i + 1) % 3] * mv[2][(i + 2) % 3];
            minus += mv[0][i] * mv[1][(i + 2) % 3] * mv[2][(i + 1) % 3];
        }
        det = plus - minus;
    }

    // cavabi cap edirik

    cout << det << endl;
}

struct Node
{
    int data;
    Node *next;

    Node(int val)
    {
        data = val;
        next = nullptr;
    }
};

class SinglyLinkedList
{
public:
    Node *head;

    SinglyLinkedList()
    {
        head = nullptr;
    }

    void insertAtHead(int val)
    {
        Node *newNode = new Node(val);
        newNode->next = head;
        head = newNode;
    }

    void insertAtEnd(int val)
    {
        Node *newNode = new Node(val);
        if (head == nullptr)
        {
            head = newNode;
            return;
        }

        Node *current = head;
        while (current->next != nullptr)
        {
            current = current->next;
        }
        current->next = newNode;
    }

    void insertAfter(int targetVal, int val)
    {
        Node *current = head;
        while (current != nullptr && current->data != targetVal)
        {
            current = current->next;
        }

        if (current == nullptr)
        {
            cout << targetVal << " elementi tapilmadi, əlavə edilə bilmədi." << endl;
            return;
        }

        Node *newNode = new Node(val);
        newNode->next = current->next;
        current->next = newNode;
    }

    void deleteNode(int val)
    {
        if (head == nullptr)
        {
            cout << "Siyahi bosdur." << endl;
            return;
        }

        if (head->data == val)
        {
            Node *del = head;
            head = head->next;
            delete del;
            return;
        }

        Node *prev = head;
        Node *curr = head->next;

        while (curr != nullptr && curr->data != val)
        {
            prev = curr;
            curr = curr->next;
        }

        if (curr == nullptr)
        {
            cout << val << " element tapilmadi." << endl;
            return;
        }

        prev->next = curr->next;
        delete curr;
    }

    void search(int val)
    {
        Node *current = head;
        while (current != nullptr)
        {
            if (current->data == val)
            {
                cout << "Element tapildi." << endl;
                return;
            }
            current = current->next;
        }
        cout << "Element tapilmadi." << endl;
    }

    int getLength()
    {
        int length = 0;
        Node *current = head;
        while (current != nullptr)
        {
            length++;
            current = current->next;
        }
        return length;
    }

    void printMinMax()
    {
        if (head == nullptr)
        {
            cout << "Siyahi boşdur." << endl;
            return;
        }

        int minVal = head->data;
        int maxVal = head->data;
        Node *current = head->next;

        while (current != nullptr)
        {
            if (current->data < minVal)
                minVal = current->data;
            if (current->data > maxVal)
                maxVal = current->data;
            current = current->next;
        }

        cout << "Maksimum element: " << maxVal << endl;
        cout << "Minimum element: " << minVal << endl;
    }

    void reverseList()
    {
        Node *prev = nullptr;
        Node *curr = head;
        Node *nextNode = nullptr;

        while (curr != nullptr)
        {
            nextNode = curr->next;
            curr->next = prev;
            prev = curr;
            curr = nextNode;
        }
        head = prev;
    }

    void printList()
    {
        Node *current = head;
        while (current != nullptr)
        {
            cout << current->data;
            if (current->next != nullptr)
                cout << " ";
            current = current->next;
        }
        cout << " NULL" << endl;
    }
};

void bagliSiyahi()
{
    SinglyLinkedList list;
//tapsiriq 1
    list.insertAtEnd(20);
    list.insertAtEnd(30);
    list.insertAtEnd(40);

    list.insertAtHead(10);
    cout << "elavelerden sonra siyahi:" << endl;
    list.printList();
//tapsiriq 2

    list.insertAfter(20, 25);
    cout << "20 den sonra 25 elave edildikden sonra:" << endl;
    list.printList();

    list.deleteNode(25);
    cout << "25 silindikden sonra:" << endl;
    list.printList();

    cout << "30 : ";
    list.search(30);
    cout << "99 : ";
    list.search(99);

    cout << "List uzunlgu = " << list.getLength() << endl;

    list.printMinMax();

    cout << "Siyahinin tersine cervrilmesi:" << endl;
    list.reverseList();
    list.printList();
}

int main() {
    int secim = -1;
    while (secim != 0) {
        cout << "\n=== LAB 1 ===\n";
        cout << "1. Matrisin transpozu\n";
        cout << "2. Iki matrisin cemi\n";
        cout << "3. Determinant\n";
        cout << "4. Bagli siyahi\n";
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
            matrisTranspoz();
        } else if (secim == 2) {
            matrisCemi();
        } else if (secim == 3) {
            determinant();
        } else if (secim == 4) {
            bagliSiyahi();
        } else if (secim != 0) {
            cout << "Yanlis secim!\n";
        }
    }
    return 0;
}
