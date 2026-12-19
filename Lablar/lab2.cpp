#include <bits/stdc++.h>
using namespace std;

using Time = chrono::steady_clock::time_point;

double ms(Time start, Time end) {
    return chrono::duration<double, milli>(end - start).count();
}

class SongNode {
public:
    int id;
    string name;
    string artist;
    int duration;
    SongNode* next;

    SongNode(int id, string name, string artist, int duration): id(id), name(name), artist(artist), duration(duration), next(nullptr) {}
};

void printSong(SongNode* song) {
    cout << "[" << song->id << "] " << song->name << " - "
         << song->artist << " (" << song->duration << " sec)" << endl;
}

class Playlist {
private:
    SongNode* head = nullptr;
    SongNode* tail = nullptr;
    int size = 0;
    int playIndex = 0;

public:
    ~Playlist() {
        while (head != nullptr) {
            SongNode* after = head->next;
            delete head;
            head = after;
        }
    }

    void addSong(int id, string name, string artist, int duration) {
        SongNode* song = new SongNode(id, name, artist, duration);
        if (head == nullptr) {
            head = song;
        } else {
            tail->next = song;
        }
        tail = song;
        size++;
    }

    bool deleteSong(int id) {
        SongNode* before = nullptr;
        SongNode* item = head;

        while (item != nullptr && item->id != id) {
            before = item;
            item = item->next;
        }

        if (item == nullptr) {
            return false;
        }

        if (before == nullptr) {
            head = item->next;
        } else {
            before->next = item->next;
        }

        if (item == tail) {
            tail = before;
        }

        delete item;
        size--;
        return true;
    }

    SongNode* searchSong(int id) {
        for (SongNode* song = head; song != nullptr; song = song->next) {
            if (song->id == id) {
                return song;
            }
        }
        return nullptr;
    }

    void displayPlaylist() {
        if (head == nullptr) {
            cout << "Playlist is empty." << endl;
            return;
        }
        for (SongNode* song = head; song != nullptr; song = song->next) {
            printSong(song);
        }
    }

    int countSongs() {
        return size;
    }

    void playNextSong() {
        if (head == nullptr) {
            cout << "Playlist is empty." << endl;
            return;
        }
        if (playIndex >= size) {
            playIndex = 0;
        }
        SongNode* song = head;
        for (int i = 0; i < playIndex; i++) {
            song = song->next;
        }
        cout << "Now playing: ";
        printSong(song);
        playIndex++;
    }
};

void playlistTest() {
    int sizes[3] = {100, 1000, 10000};
    cout << "Count\tInsert(ms)\tSearch(ms)\tDelete(ms)" << endl;

    for (int n : sizes) {
        Playlist testList;
        volatile int sink = 0;

        Time t1 = chrono::steady_clock::now();
        for (int i = 1; i <= n; i++) {
            testList.addSong(i, "Song", "Artist", 180);
        }

        Time t2 = chrono::steady_clock::now();
        for (int i = 1; i <= n; i++) {
            if (testList.searchSong(n) != nullptr) {
                sink = sink + 1;
            }
        }

        Time t3 = chrono::steady_clock::now();
        for (int i = n; i >= 1; i--) {
            testList.deleteSong(i);
        }

        Time t4 = chrono::steady_clock::now();
        cout << n << "\t" << ms(t1, t2) << "\t" << ms(t2, t3) << "\t" << ms(t3, t4) << endl;
    }
}

void playlist() {
    Playlist musicList;
    int choice = 0;
    int id, duration;
    string name, artist;

    while (choice != 8) {
        cout << "\n1) Add Song\n2) Delete Song\n3) Search Song\n4) Display Playlist\n"
             << "5) Play Next Song\n6) Count Songs\n7) Run Performance Test\n8) Exit\nChoice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            choice = 0;
            continue;
        }

        switch (choice) {
        case 1:
            cout << "ID: ";
            cin >> id;
            cin.ignore(1000, '\n');
            if (musicList.searchSong(id) != nullptr) {
                cout << "This ID already exists." << endl;
                break;
            }
            cout << "Name: ";
            getline(cin, name);
            cout << "Artist: ";
            getline(cin, artist);
            cout << "Duration (sec): ";
            cin >> duration;
            musicList.addSong(id, name, artist, duration);
            cout << "Song added successfully." << endl;
            break;

        case 2:
            cout << "ID to delete: ";
            cin >> id;
            if (musicList.deleteSong(id)) {
                cout << "Song deleted successfully." << endl;
            } else {
                cout << "Song not found." << endl;
            }
            break;

        case 3:
            cout << "ID to search: ";
            cin >> id;
            if (musicList.searchSong(id) != nullptr) {
                printSong(musicList.searchSong(id));
            } else {
                cout << "Song not found." << endl;
            }
            break;

        case 4:
            musicList.displayPlaylist();
            break;

        case 5:
            musicList.playNextSong();
            break;

        case 6:
            cout << "Total songs: " << musicList.countSongs() << endl;
            break;

        case 7:
            playlistTest();
            break;

        case 8:
            break;

        default:
            cout << "Invalid choice." << endl;
        }
    }
}

class PageNode
{
public:
    int id;
    string url;
    time_t visitTime;
    PageNode *next;

    PageNode(int id, string url)
        : id(id), url(url), visitTime(time(nullptr)), next(nullptr) {}
};

void printPage(PageNode *page)
{
    cout << "[" << page->id << "] " << page->url
         << " (" << put_time(localtime(&page->visitTime), "%H:%M:%S") << ")" << endl;
}

class BrowserHistory
{
private:
    PageNode *top = nullptr;
    int size = 0;

public:
    ~BrowserHistory()
    {
        while (top != nullptr)
        {
            PageNode *after = top->next;
            delete top;
            top = after;
        }
    }

    void visitPage(int id, string url)
    {
        PageNode *page = new PageNode(id, url);
        page->next = top;
        top = page;
        size++;
    }

    bool goBack()
    {
        if (top == nullptr)
        {
            return false;
        }
        PageNode *old = top;
        top = top->next;
        delete old;
        size--;
        return true;
    }

    PageNode *currentPage()
    {
        return top;
    }

    void displayHistory()
    {
        if (top == nullptr)
        {
            cout << "History is empty." << endl;
            return;
        }
        cout << "TOP" << endl;
        for (PageNode *page = top; page != nullptr; page = page->next)
        {
            printPage(page);
        }
        cout << "BOTTOM" << endl;
    }

    int countPages()
    {
        return size;
    }
};

void browserTest()
{
    int sizes[3] = {100, 1000, 10000};
    cout << "Count\tPush(ms)\tPop(ms)" << endl;

    for (int n : sizes)
    {
        BrowserHistory testHistory;

        Time t1 = chrono::steady_clock::now();
        for (int i = 1; i <= n; i++)
        {
            testHistory.visitPage(i, "www.example.com");
        }

        Time t2 = chrono::steady_clock::now();
        for (int i = 1; i <= n; i++)
        {
            testHistory.goBack();
        }

        Time t3 = chrono::steady_clock::now();
        cout << n << "\t" << ms(t1, t2) << "\t" << ms(t2, t3) << endl;
    }
}

void browserHistory()
{
    BrowserHistory browser;
    int choice = 0;
    int nextPageId = 1;
    string url;

    while (choice != 6)
    {
        cout << "\n1. Visit Page\n2. Back\n3. Current Page\n"
             << "4. Display History\n5. Run Performance Test\n6. Exit\nChoice: ";

        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(1000, '\n');
            choice = 0;
            continue;
        }

        switch (choice)
        {
        case 1:
            cin.ignore(1000, '\n');
            cout << "URL: ";
            getline(cin, url);
            browser.visitPage(nextPageId, url);
            nextPageId++;
            cout << "Page visited." << endl;
            break;

        case 2:
            if (browser.countPages() <= 1)
            {
                cout << "No previous page." << endl;
            }
            else
            {
                browser.goBack();
                cout << "Back to: ";
                printPage(browser.currentPage());
            }
            break;

        case 3:
            if (browser.currentPage() == nullptr)
            {
                cout << "History is empty." << endl;
            }
            else
            {
                printPage(browser.currentPage());
            }
            break;

        case 4:
            browser.displayHistory();
            cout << "Total pages: " << browser.countPages() << endl;
            break;

        case 5:
            browserTest();
            break;

        case 6:
            break;

        default:
            cout << "Invalid choice." << endl;
        }
    }
}

class PassengerNode
{
public:
    int id;
    string name;
    string flightNumber;
    PassengerNode *next;

    PassengerNode(int id, string name, string flightNumber)
        : id(id), name(name), flightNumber(flightNumber), next(nullptr) {}
};

void printPassenger(PassengerNode *passenger)
{
    cout << "[" << passenger->id << "] " << passenger->name
         << " - Flight " << passenger->flightNumber << endl;
}

class CheckInQueue
{
private:
    PassengerNode *front = nullptr;
    PassengerNode *rear = nullptr;
    int size = 0;

public:
    ~CheckInQueue()
    {
        while (front != nullptr)
        {
            PassengerNode *after = front->next;
            delete front;
            front = after;
        }
    }

    void addPassenger(int id, string name, string flightNumber)
    {
        PassengerNode *passenger = new PassengerNode(id, name, flightNumber);
        if (front == nullptr)
        {
            front = passenger;
        }
        else
        {
            rear->next = passenger;
        }
        rear = passenger;
        size++;
    }

    bool checkInPassenger()
    {
        if (front == nullptr)
        {
            return false;
        }
        PassengerNode *old = front;
        front = front->next;
        if (front == nullptr)
        {
            rear = nullptr;
        }
        delete old;
        size--;
        return true;
    }

    PassengerNode *peekNextPassenger()
    {
        return front;
    }

    void displayQueue()
    {
        if (front == nullptr)
        {
            cout << "Queue is empty." << endl;
            return;
        }
        cout << "FRONT" << endl;
        for (PassengerNode *passenger = front; passenger != nullptr; passenger = passenger->next)
        {
            printPassenger(passenger);
        }
        cout << "REAR" << endl;
    }

    int countPassengers()
    {
        return size;
    }
};

void queueTest()
{
    int sizes[3] = {100, 1000, 10000};
    cout << "Count\tEnqueue(ms)\tDequeue(ms)\tPeek(ms)" << endl;

    for (int n : sizes)
    {
        CheckInQueue testQueue;
        volatile int sink = 0;

        Time t1 = chrono::steady_clock::now();
        for (int i = 1; i <= n; i++)
        {
            testQueue.addPassenger(i, "Passenger", "AZ100");
        }

        Time t2 = chrono::steady_clock::now();
        for (int i = 1; i <= n; i++)
        {
            if (testQueue.peekNextPassenger() != nullptr)
            {
                sink = sink + 1;
            }
        }

        Time t3 = chrono::steady_clock::now();
        for (int i = 1; i <= n; i++)
        {
            testQueue.checkInPassenger();
        }

        Time t4 = chrono::steady_clock::now();
        cout << n << "\t" << ms(t1, t2) << "\t" << ms(t3, t4) << "\t" << ms(t2, t3) << endl;
    }
}

void checkIn()
{
    CheckInQueue airport;
    int choice = 0;
    int nextPassengerId = 1;
    string name;
    string flightNumber;

    while (choice != 7)
    {
        cout << "\n1. Add Passenger\n2. Check-In Passenger\n3. Peek Next Passenger\n"
             << "4. Display Queue\n5. Count Passengers\n6. Run Performance Test\n7. Exit\nChoice: ";

        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(1000, '\n');
            choice = 0;
            continue;
        }

        switch (choice)
        {
        case 1:
            cin.ignore(1000, '\n');
            cout << "Passenger name: ";
            getline(cin, name);
            cout << "Flight number: ";
            getline(cin, flightNumber);
            airport.addPassenger(nextPassengerId, name, flightNumber);
            nextPassengerId++;
            cout << "Passenger added." << endl;
            break;

        case 2:
            if (airport.peekNextPassenger() == nullptr)
            {
                cout << "Queue is empty." << endl;
            }
            else
            {
                cout << airport.peekNextPassenger()->name << " checked in successfully." << endl;
                airport.checkInPassenger();
            }
            break;

        case 3:
            if (airport.peekNextPassenger() == nullptr)
            {
                cout << "Queue is empty." << endl;
            }
            else
            {
                cout << "Next passenger: ";
                printPassenger(airport.peekNextPassenger());
            }
            break;

        case 4:
            airport.displayQueue();
            break;

        case 5:
            cout << "Total passengers: " << airport.countPassengers() << endl;
            break;

        case 6:
            queueTest();
            break;

        case 7:
            break;

        default:
            cout << "Invalid choice." << endl;
        }
    }
}

int main() {
    int secim = -1;
    while (secim != 0) {
        cout << "\n=== LAB 2 ===\n";
        cout << "1. Playlist (Linked List)\n";
        cout << "2. Browser History (Stack)\n";
        cout << "3. Airport Check-in (Queue)\n";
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
            playlist();
        } else if (secim == 2) {
            browserHistory();
        } else if (secim == 3) {
            checkIn();
        } else if (secim != 0) {
            cout << "Yanlis secim!\n";
        }
    }
    return 0;
}
