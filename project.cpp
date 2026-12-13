#include <bits/stdc++.h>
using namespace std;

struct Song {
    string name;
    int duration;               // seconds
    int rating;                 // 1 to 10
    Song *prev = nullptr, *next = nullptr;
};

Song *head = nullptr, *current = nullptr;
vector<Song*> sortedList;      // songs sorted by name
bool changed = true;           // true = needs sorting again

// Read a whole line; exit cleanly if input ends
string readLine(const string &msg) {
    cout << msg;
    string s;
    if (!getline(cin, s)) exit(0);
    return s;
}

// Read a number; returns -1 for invalid input
int readInt(const string &msg) {
    string s = readLine(msg);
    if (s.empty() || s.size() > 6 || s.find_first_not_of("0123456789") != string::npos)
        return -1;
    return stoi(s);
}

// Linked list -> vector
vector<Song*> toVector() {
    vector<Song*> v;
    for (Song *t = head; t; t = t->next) v.push_back(t);
    return v;
}

// Put a new song at the end of the list
void appendSong(const string &name, int duration, int rating) {
    Song *s = new Song{name, duration, rating};
    if (!head) {
        head = current = s;
    } else {
        Song *t = head;
        while (t->next) t = t->next;
        t->next = s;
        s->prev = t;
    }
    changed = true;
}

// Save all songs to a file (3 lines per song)
void saveSongs() {
    ofstream file("songs.txt");
    for (Song *t = head; t; t = t->next)
        file << t->name << "\n" << t->duration << "\n" << t->rating << "\n";
}

// Load songs when the program starts
void loadSongs() {
    ifstream file("songs.txt");
    string name;
    int duration, rating;
    while (getline(file, name) && file >> duration >> rating) {
        file.ignore();                  // skip the newline
        appendSong(name, duration, rating);
    }
}

void addSong() {
    string name = readLine("Enter song name: ");
    int duration = readInt("Duration (seconds): ");
    int rating = readInt("Rating (1-10): ");
    if (name.empty() || duration <= 0 || rating < 1 || rating > 10) { cout << "Invalid input!\n"; return; }

    appendSong(name, duration, rating);
    saveSongs();
    cout << "Added!\n";
}

void display() {
    if (!head) { cout << "Playlist is empty!\n"; return; }
    for (Song *t = head; t; t = t->next)
        cout << (t == current ? "-> " : "   ") << t->name << " (" << t->duration << "s, rating " << t->rating << ")\n";
}

void play(Song *s) {
    if (!s) { cout << "No song available!\n"; return; }
    current = s;
    cout << "Now Playing: " << current->name << "\n";
}

void deleteSong() {
    if (!current) { cout << "Playlist is empty!\n"; return; }
    Song *t = current;
    if (t->prev) t->prev->next = t->next;
    else head = t->next;
    if (t->next) t->next->prev = t->prev;
    current = t->next ? t->next : t->prev;
    cout << "Deleted: " << t->name << "\n";
    delete t;
    changed = true;
    saveSongs();
}

// =============== ALGORITHMS ===============

// 1. Merge Sort by name: O(n log n)
void mergeSort(vector<Song*> &v, int l, int r) {
    if (l >= r) return;
    int m = (l + r) / 2;
    mergeSort(v, l, m);
    mergeSort(v, m + 1, r);

    vector<Song*> temp;
    int i = l, j = m + 1;
    while (i <= m && j <= r)
        temp.push_back(v[i]->name <= v[j]->name ? v[i++] : v[j++]);
    while (i <= m) temp.push_back(v[i++]);
    while (j <= r) temp.push_back(v[j++]);

    for (int k = 0; k < (int)temp.size(); k++) v[l + k] = temp[k];
}

// Sort again only if a song was added or deleted
void updateSorted() {
    if (!changed) return;
    sortedList = toVector();
    mergeSort(sortedList, 0, (int)sortedList.size() - 1);
    changed = false;
}

// 2. Binary Search by name: O(log n)
void binarySearch() {
    string key = readLine("Enter song name: ");
    updateSorted();

    int low = 0, high = (int)sortedList.size() - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (sortedList[mid]->name == key) {
            play(sortedList[mid]);      // found, so play it
            return;
        }
        if (sortedList[mid]->name < key) low = mid + 1;
        else high = mid - 1;
    }
    cout << "Not found!\n";
}

void showSorted() {
    updateSorted();
    for (Song *t : sortedList) cout << t->name << "\n";
}

// 3. 0/1 Knapsack: highest total rating within a time limit, O(n * T)
void bestPlaylist() {
    int minutes = readInt("Time limit (minutes, max 600): ");
    if (minutes <= 0 || minutes > 600) { cout << "Invalid input!\n"; return; }

    vector<Song*> v = toVector();
    int n = v.size(), T = minutes * 60;
    vector<vector<int>> dp(n + 1, vector<int>(T + 1, 0));

    for (int i = 1; i <= n; i++)
        for (int t = 0; t <= T; t++) {
            dp[i][t] = dp[i - 1][t];                       // skip song
            int d = v[i - 1]->duration;
            if (d <= t)                                    // take song
                dp[i][t] = max(dp[i][t], dp[i - 1][t - d] + v[i - 1]->rating);
        }

    cout << "Best total rating: " << dp[n][T] << "\n";
    for (int i = n, t = T; i > 0; i--)                     // find chosen songs
        if (dp[i][t] != dp[i - 1][t]) {
            cout << "  " << v[i - 1]->name << "\n";
            t -= v[i - 1]->duration;
        }
}

// ==========================================

int main() {
    loadSongs();
    int choice;
    do {
        cout << "\n===== Music Playlist Manager =====\n"
             << "1. Add Song\n"
             << "2. Play Current Song\n"
             << "3. Play Next Song\n"
             << "4. Play Previous Song\n"
             << "5. Delete Current Song\n"
             << "6. Display Playlist\n"
             << "7. Search Song\n"
             << "8. Sorted List\n"
             << "9. Best Playlist\n"
             << "10. Exit\n";

             cout << "\n";
        choice = readInt("Enter your choice: ");
        switch (choice) {
            case 1: addSong(); break;
            case 2: play(current); break;
            case 3: play(current ? current->next : nullptr); break;
            case 4: play(current ? current->prev : nullptr); break;
            case 5: deleteSong(); break;
            case 6: display(); break;
            case 7: binarySearch(); break;
            case 8: showSorted(); break;
            case 9: bestPlaylist(); break;
            case 10: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 10);

    for (Song *s : toVector()) delete s;   // free memory
    return 0;
}