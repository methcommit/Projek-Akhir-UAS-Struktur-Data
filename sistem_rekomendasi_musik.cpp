#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <algorithm>
#include <iomanip>
#include <cmath>
#include <climits>
#include <limits>
using namespace std;

struct Lagu {
    int id;
    string judul, artis, genre;
    int tahun;
    double rating;
};

vector<Lagu> db;
vector<vector<pair<int,int>>> adj;

string lower(string s) {
    for (auto &c : s) c = tolower((unsigned char)c);
    return s;
}

int bacaInt() {
    int x;
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Input tidak valid, ulangi: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return x;
}

// ================= DATA =================
void muatData() {
        db = {
            {1,  "Blinding Lights",       "The Weeknd",      "Pop",      2019, 4.8},
            {2,  "Save Your Tears",       "The Weeknd",      "Pop",      2020, 4.6},
            {3,  "Starboy",               "The Weeknd",      "R&B",      2016, 4.5},
            {4,  "Levitating",            "Dua Lipa",        "Pop",      2020, 4.5},
            {5,  "Believer",              "Imagine Dragons", "Rock",     2017, 4.3},
            {6,  "Thunder",               "Imagine Dragons", "Rock",     2017, 4.2},
            {7,  "Bohemian Rhapsody",     "Queen",           "Rock",     1975, 4.9},
            {8,  "Dont Stop Me Now",      "Queen",           "Rock",     1979, 4.7},
            {9,  "Someone Like You",      "Adele",           "Pop",      2011, 4.6},
            {10, "Hello",                 "Adele",           "Pop",      2015, 4.4},
            {11, "Shape of You",          "Ed Sheeran",      "Pop",      2017, 4.5},
            {12, "Perfect",               "Ed Sheeran",      "Pop",      2017, 4.7},
            {13, "As It Was",             "Harry Styles",    "Pop",      2022, 4.7},
            {14, "Watermelon Sugar",      "Harry Styles",    "Pop",      2020, 4.4},
            {15, "Cruel Summer",          "Taylor Swift",    "Pop",      2019, 4.8},
            {16, "Anti-Hero",             "Taylor Swift",    "Pop",      2022, 4.5},
            {17, "bad guy",               "Billie Eilish",   "Pop",      2019, 4.5},
            {18, "Happier Than Ever",     "Billie Eilish",   "Pop",      2021, 4.6},
            {19, "Smells Like Teen",      "Nirvana",         "Rock",     1991, 4.8},
            {20, "In Bloom",              "Nirvana",         "Rock",     1991, 4.5},
            {21, "Hotel California",      "Eagles",          "Rock",     1976, 4.9},
            {22, "Sweet Child OMine",     "Guns N Roses",    "Rock",     1987, 4.8},
            {23, "Numb",                  "Linkin Park",     "Rock",     2003, 4.8},
            {24, "In the End",            "Linkin Park",     "Rock",     2000, 4.7},
            {25, "Viva La Vida",          "Coldplay",        "Rock",     2008, 4.7},
            {26, "Yellow",                "Coldplay",        "Rock",     2000, 4.8},
            {27, "Redbone",               "Childish Gambino", "R&B",      2016, 4.7},
            {28, "Kill Bill",             "SZA",             "R&B",      2022, 4.6},
            {29, "Snooze",                "SZA",             "R&B",      2023, 4.7},
            {30, "Earned It",             "The Weeknd",      "R&B",      2015, 4.4},
            {31, "Leave The Door Open",   "Bruno Mars",      "R&B",      2021, 4.8},
            {32, "Uptown Funk",           "Bruno Mars",      "Pop",      2014, 4.7},
            {33, "Just the Way You Are",  "Bruno Mars",      "Pop",      2010, 4.6},
            {34, "Get Lucky",             "Daft Punk",       "Electronic", 2013, 4.7},
            {35, "One More Time",         "Daft Punk",       "Electronic", 2000, 4.6},
            {36, "Faded",                 "Alan Walker",     "Electronic", 2015, 4.5},
            {37, "Alone",                 "Alan Walker",     "Electronic", 2016, 4.3},
            {38, "Wake Me Up",            "Avicii",          "Electronic", 2013, 4.7},
            {39, "Levels",                "Avicii",          "Electronic", 2011, 4.6},
            {40, "Closer",                "The Chainsmokers","Electronic", 2016, 4.4},
            {41, "Titanium",              "David Guetta",    "Electronic", 2011, 4.6},
            {42, "HUMBLE.",               "Kendrick Lamar",  "Hip-Hop",  2017, 4.7},
            {43, "Not Like Us",           "Kendrick Lamar",  "Hip-Hop",  2024, 4.6},
            {44, "SICKO MODE",            "Travis Scott",    "Hip-Hop",  2018, 4.6},
            {45, "Gods Plan",             "Drake",           "Hip-Hop",  2018, 4.5},
            {46, "Lose Yourself",         "Eminem",          "Hip-Hop",  2002, 4.9},
            {47, "Without Me",            "Eminem",          "Hip-Hop",  2002, 4.7},
            {48, "Hati-Hati di Jalan",    "Tulus",           "Pop",      2022, 4.8},
            {49, "Monolog",               "Pamungkas",       "Indie",    2018, 4.6},
            {50, "To the Bone",           "Pamungkas",       "Indie",    2019, 4.7},
            {51, "Lathi",                 "Weird Genius",    "Electronic", 2020, 4.6},
            {52, "Sial",                  "Mahalini",        "Pop",      2023, 4.7},
            {53, "Komang",                "Raim Laode",      "Pop",      2022, 4.8},
            {54, "Rewrite The Stars",     "Anne-Marie",      "Pop",      2018, 4.6},
            {55, "Photograph",            "Ed Sheeran",      "Pop",      2014, 4.7}
        };
}

void tampil(const vector<Lagu> &v) {
    cout << left << setw(4) << "ID" << setw(22) << "Judul" << setw(18) << "Artis"
         << setw(7) << "Genre" << setw(7) << "Tahun" << "Rating\n";
    cout << string(66, '-') << "\n";
    for (auto &l : v)
        cout << left << setw(4) << l.id << setw(22) << l.judul << setw(18) << l.artis
             << setw(7) << l.genre << setw(7) << l.tahun << fixed << setprecision(1) << l.rating << "\n";
}

// ================= SORTING (MERGE SORT) =================
typedef bool (*Cmp)(const Lagu&, const Lagu&); 

bool ratingDesc(const Lagu &a, const Lagu &b) { return a.rating > b.rating; }
bool tahunAsc(const Lagu &a, const Lagu &b)   { return a.tahun < b.tahun; }
bool judulAsc(const Lagu &a, const Lagu &b)   { return lower(a.judul) < lower(b.judul); }

void gabung(vector<Lagu> &a, int l, int m, int r, Cmp dulu) {
    vector<Lagu> L(a.begin() + l, a.begin() + m + 1), R(a.begin() + m + 1, a.begin() + r + 1);
    size_t i = 0, j = 0; int k = l;
    while (i < L.size() && j < R.size()) {
        if (!dulu(R[j], L[i])) a[k++] = L[i++]; 
        else                   a[k++] = R[j++];
    }
    while (i < L.size()) a[k++] = L[i++];
    while (j < R.size()) a[k++] = R[j++];
}

void mergeSort(vector<Lagu> &a, int l, int r, Cmp dulu) {
    if (l >= r) return;
    int m = (l + r) / 2;
    mergeSort(a, l, m, dulu);
    mergeSort(a, m + 1, r, dulu);
    gabung(a, l, m, r, dulu);
}

// ================= SEARCHING =================
void cariJudulLinear(const string &kw) {
    bool ada = false;
    vector<Lagu> hasil;
    for (auto &l : db)
        if (lower(l.judul).find(lower(kw)) != string::npos) hasil.push_back(l);
    if (hasil.empty()) cout << "Lagu tidak ditemukan.\n";
    else tampil(hasil);
}

void cariGenre(const string &g) {
    vector<Lagu> hasil;
    for (auto &l : db)
        if (lower(l.genre) == lower(g)) hasil.push_back(l);
    if (hasil.empty()) cout << "Genre tidak ditemukan.\n";
    else tampil(hasil);
}

int binarySearchJudul(const vector<Lagu> &v, const string &kw) {
    int lo = 0, hi = (int)v.size() - 1;
    string key = lower(kw);
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        string cur = lower(v[mid].judul);
        if (cur == key) return mid;
        if (cur < key) lo = mid + 1;
        else hi = mid - 1;
    }
    return -1;
}

// ================= GRAPH =================
int kemiripan(const Lagu &a, const Lagu &b) {
    int s = 0;
    if (a.genre == b.genre) s += 3;
    if (a.artis == b.artis) s += 2;
    if (abs(a.tahun - b.tahun) <= 3) s += 1;
    if (fabs(a.rating - b.rating) < 0.35) s += 1;
    return s;
}

void bangunGraph() {
    int n = db.size();
    adj.assign(n, {});
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) {
            int w = kemiripan(db[i], db[j]);
            if (w >= 3) {
                adj[i].push_back({j, w});
                adj[j].push_back({i, w});
            }
        }
}

void tampilGraph() {
    for (size_t i = 0; i < db.size(); i++) {
        cout << db[i].judul << " -> ";
        for (auto &e : adj[i]) cout << db[e.first].judul << "(" << e.second << ") ";
        cout << "\n";
    }
}

void rekomendasi(int s, int top = 5) {
    vector<pair<int,int>> tet = adj[s];
    sort(tet.begin(), tet.end(), [](const pair<int,int> &a, const pair<int,int> &b) {
        if (a.second != b.second) return a.second > b.second;
        if (db[a.first].rating != db[b.first].rating) return db[a.first].rating > db[b.first].rating;
        return a.first < b.first;
    });
    cout << "Rekomendasi untuk \"" << db[s].judul << "\":\n";
    if (tet.empty()) { cout << "Tidak ada lagu mirip.\n"; return; }
    for (int i = 0; i < (int)tet.size() && i < top; i++) {
        auto &l = db[tet[i].first];
        cout << i + 1 << ". " << l.judul << " - " << l.artis << " [" << l.genre
             << ", " << l.tahun << ", rating " << fixed << setprecision(1) << l.rating
             << "] skor kemiripan " << tet[i].second << "\n";
    }
}

void bfs(int s, int maxLevel = 2) {
    int n = db.size();
    vector<int> level(n, -1);
    queue<int> q;
    level[s] = 0; q.push(s);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        if (u != s) cout << "Level " << level[u] << ": " << db[u].judul << " - " << db[u].artis << "\n";
        if (level[u] == maxLevel) continue;
        for (auto &e : adj[u])
            if (level[e.first] == -1) {
                level[e.first] = level[u] + 1;
                q.push(e.first);
            }
    }
}

void rute(int s, int t) {
    int n = db.size();
    vector<int> dist(n, INT_MAX), prev(n, -1);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    dist[s] = 0; pq.push({0, s});
    while (!pq.empty()) {
        pair<int,int> p = pq.top(); pq.pop();
        int d = p.first, u = p.second;
        if (d > dist[u]) continue;
        for (auto &e : adj[u]) {
            int v = e.first, c = 8 - e.second; 
            if (dist[u] + c < dist[v]) {
                dist[v] = dist[u] + c;
                prev[v] = u;
                pq.push({dist[v], v});
            }
        }
    }
    if (dist[t] == INT_MAX) { cout << "Tidak ada rute.\n"; return; }
    vector<int> path;
    for (int x = t; x != -1; x = prev[x]) path.push_back(x);
    reverse(path.begin(), path.end());
    cout << "Rute playlist (total biaya " << dist[t] << "):\n";
    for (size_t i = 0; i < path.size(); i++)
        cout << db[path[i]].judul << (i + 1 < path.size() ? " -> " : "\n");
}

// ================= MAIN =================
int pilihLagu() {
    tampil(db);
    cout << "Masukkan ID lagu: ";
    int id = bacaInt();
    if (id < 1 || id > (int)db.size()) { cout << "ID tidak valid.\n"; return -1; }
    return id - 1;
}


int main() {
    muatData();
    bangunGraph();
    int pil;
    do {
        cout << "\n===== SISTEM REKOMENDASI MUSIK =====\n"
             << "1. Tampilkan semua lagu\n2. Urutkan lagu\n3. Cari judul (Linear Search)\n"
             << "4. Cari genre (Linear Search)\n5. Cari judul persis (Binary Search)\n"
             << "6. Rekomendasi lagu (Graph)\n7. Jelajah lagu terkait (BFS)\n"
             << "8. Rute playlist (Dijkstra)\n9. Tampilkan graph\n0. Keluar\nPilih: ";
        pil = bacaInt();
        string s;
        if (pil == 1) tampil(db);
        else if (pil == 2) {
            cout << "Urutkan berdasarkan: 1) Rating (tinggi-rendah) 2) Tahun (lama-baru) 3) Judul (A-Z): ";
            int k = bacaInt();
            vector<Lagu> c = db;
            Cmp f = (k == 1) ? ratingDesc : (k == 2) ? tahunAsc : judulAsc;
            mergeSort(c, 0, c.size() - 1, f);
            tampil(c);
        }
        else if (pil == 3) { cout << "Judul: "; getline(cin, s); cariJudulLinear(s); }
        else if (pil == 4) { cout << "Genre: "; getline(cin, s); cariGenre(s); }
        else if (pil == 5) {
            cout << "Judul persis: "; getline(cin, s);
            vector<Lagu> c = db;
            mergeSort(c, 0, c.size() - 1, judulAsc);
            int idx = binarySearchJudul(c, s);
            if (idx == -1) cout << "Lagu tidak ditemukan.\n";
            else { vector<Lagu> h = {c[idx]}; tampil(h); }
        }
        else if (pil == 6) { int i = pilihLagu(); if (i >= 0) rekomendasi(i); }
        else if (pil == 7) { int i = pilihLagu(); if (i >= 0) bfs(i); }
        else if (pil == 8) {
            cout << "Lagu asal:\n";  int a = pilihLagu();
            cout << "Lagu tujuan:\n"; int b = pilihLagu();
            if (a >= 0 && b >= 0) rute(a, b);
        }
        else if (pil == 9) tampilGraph();
    } while (pil != 0);
    return 0;
}