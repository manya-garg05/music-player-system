#include <iostream>
#include <iomanip>
#include <vector>
#include <stack>
#include <queue>
#include <string>
#include <algorithm>

using namespace std;

//doubly ll
struct Song {
    string name;
    Song* prev;
    Song* next;
    Song(string n) : name(n), prev(nullptr), next(nullptr) {}
};

class MusicPlayer {
private:
    Song* head = nullptr;
    Song* tail = nullptr;
    Song* current = nullptr;

    stack<string> recent;
    queue<string> upcoming;

public:
    //to check for duplicates
    bool exists(const string& name) {
        for (Song* t = head; t; t = t->next)
            if (t->name == name) return true;
        return false;
    }

   //add song
    void addSong(const string& name) {
        if (name.empty()) {
            cout << "Song name cannot be empty.\n";
            return;
        }
        if (exists(name)) {
            cout << "Song already exists in playlist.\n";
            return;
        }

        Song* s = new Song(name);
        if (!head) head = tail = s;
        else {
            tail->next = s;
            s->prev = tail;
            tail = s;
        }
        cout << "\"" << name << "\" added to playlist.\n";
    }

    //display song
    void display() {
        if (!head) {
            cout << "Playlist is empty.\n";
            return;
        }

        cout << "\n================ PLAYLIST ================\n";
        cout << left << setw(5) << "No"
             << setw(35) << "Song Name"
             << setw(10) << "Status" << endl;
        cout << "------------------------------------------\n";

        int i = 1;
        for (Song* t = head; t; t = t->next) {
            cout << setw(5) << i++
                 << setw(35) << t->name
                 << setw(10) << (t == current ? "Playing" : "-")
                 << endl;
        }
    }

    //play
    void play(const string& name) {
        for (Song* t = head; t; t = t->next) {
            if (t->name == name) {
                current = t;
                recent.push(name);
                cout << " Now Playing: " << name << endl;
                return;
            }
        }
        cout << " Song not found in playlist.\n";
    }

    void next() {
        if (current && current->next) {
            current = current->next;
            recent.push(current->name);
            cout << " Now Playing: " << current->name << endl;
        } else {
            cout << " No next song.\n";
        }
    }

    void previous() {
        if (current && current->prev) {
            current = current->prev;
            recent.push(current->name);
            cout << "Now Playing: " << current->name << endl;
        } else {
            cout << " No previous song.\n";
        }
    }

    //delete
    void remove(const string& name) {
        for (Song* t = head; t; t = t->next) {
            if (t->name == name) {
                if (t == head) head = t->next;
                if (t == tail) tail = t->prev;
                if (t->prev) t->prev->next = t->next;
                if (t->next) t->next->prev = t->prev;
                delete t;
                cout << "Song deleted.\n";
                return;
            }
        }
        cout << " Song not found.\n";
    }

    //recent 
    void showRecent() {
        if (recent.empty()) {
            cout << "No recently played songs.\n";
            return;
        }
        stack<string> t = recent;
        cout << "\nRecently Played:\n";
        while (!t.empty()) {
            cout << "- " << t.top() << endl;
            t.pop();
        }
    }

    //upcoming
    void addUpcoming(const string& name) {
        if (!exists(name)) {
            cout << " Add the song to playlist first.\n";
            return;
        }
        upcoming.push(name);
        cout << " Added to upcoming queue.\n";
    }

    void playUpcoming() {
        if (upcoming.empty()) {
            cout << " No upcoming songs.\n";
            return;
        }
        play(upcoming.front());
        upcoming.pop();
    }
};

//predefined library 
vector<string> englishPop = {"Believer", "Perfect", "Memories", "Shape of You","Wonder","Heavy","Mercy","Ruin",
    "Senorita"
};

vector<string> hindiBollywood = {"Tum Hi Ho", "Kesariya", "Apna Bana Le", "Raataan Lambiyan","Tum Mere ho","Pal",
"Bargad","ishq","boyfriend"};

void showLibrary(const vector<string>& v) {
    cout << "\n------------------------------------------\n";
    cout << left << setw(5) << "No" << setw(35) << "Song Name" << endl;
    cout << "------------------------------------------\n";
    for (int i = 0; i < v.size(); i++)
        cout << setw(5) << i + 1 << setw(35) << v[i] << endl;
}

int main() {
    MusicPlayer mp;
    int choice;

    do {
        cout << "\n====== MUSIC PLAYER ======\n";
        cout << "1. Browse Song Library\n";
        cout << "2. Add Custom Song\n";
        cout << "3. Display Playlist\n";
        cout << "4. Play Song\n";
        cout << "5. Next Song\n";
        cout << "6. Previous Song\n";
        cout << "7. Delete Song\n";
        cout << "8. Recently Played\n";
        cout << "9. Add Upcoming Song\n";
        cout << "10. Play Upcoming Song\n";
        cout << "0. Exit\n";
        cout << "Choice: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            cout << "\nSelect Genre:\n1. English Pop\n2. Hindi Bollywood\nChoice: ";
            int g; cin >> g;

            vector<string>* lib =
                (g == 1 ? &englishPop : g == 2 ? &hindiBollywood : nullptr);

            if (!lib) continue;

            showLibrary(*lib);
            cout << "Select song number to add (0 cancel): ";
            int s; cin >> s;

            if (s > 0 && s <= lib->size())
                mp.addSong((*lib)[s - 1]);
        }

        else if (choice == 2) {
            string s;
            cout << "Enter custom song name: ";
            getline(cin, s);
            mp.addSong(s);
        }

        else if (choice == 3) mp.display();
        else if (choice == 4) {
            string s; cout << "Enter song name: "; getline(cin, s);
            mp.play(s);
        }
        else if (choice == 5) mp.next();
        else if (choice == 6) mp.previous();
        else if (choice == 7) {
            string s; cout << "Enter song name to delete: "; getline(cin, s);
            mp.remove(s);
        }
        else if (choice == 8) mp.showRecent();
        else if (choice == 9) {
            string s; cout << "Enter song name: "; getline(cin, s);
            mp.addUpcoming(s);
        }
        else if (choice == 10) mp.playUpcoming();

    } while (choice != 0);

    cout << " Exiting Music Player.\n";
    return 0;
}
