#ifndef MUSIC_ENGINE_H
#define MUSIC_ENGINE_H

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

enum class SortMode {
    RatingDesc,
    TahunAsc,
    JudulAsc
};

struct Lagu {
    int id;
    string judul;
    string artis;
    string genre;
    int tahun;
    double rating;
};

struct HasilRekomendasi {
    Lagu lagu;
    int skorKemiripan;
};

struct ItemBFS {
    int level;
    Lagu lagu;
};

struct EdgeInfo {
    int tujuanIdx;
    Lagu laguTujuan;
    int bobotKemiripan;
};

struct HasilRute {
    bool ditemukan = false;
    int totalBiaya = 0;
    vector<int> indeksJalur;
    vector<Lagu> laguJalur;
};

class MusicRecommender {
private:
    vector<Lagu> db;
    vector<vector<pair<int, int>>> adj; // {index_lagu, bobot_kemiripan}

    static string toLower(const string &s) {
        string out = s;
        for (char &c : out) {
            c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
        }
        return out;
    }

    static bool lebihDulu(const Lagu &a, const Lagu &b, SortMode mode) {
        switch (mode) {
        case SortMode::RatingDesc:
            return a.rating > b.rating;
        case SortMode::TahunAsc:
            return a.tahun < b.tahun;
        case SortMode::JudulAsc:
            return toLower(a.judul) < toLower(b.judul);
        }
        return false;
    }

    static void gabung(vector<Lagu> &a, int l, int m, int r, SortMode mode) {
        vector<Lagu> L(a.begin() + l, a.begin() + m + 1);
        vector<Lagu> R(a.begin() + m + 1, a.begin() + r + 1);

        size_t i = 0, j = 0;
        int k = l;

        while (i < L.size() && j < R.size()) {
            if (!lebihDulu(R[j], L[i], mode)) {
                a[k++] = L[i++];
            } else {
                a[k++] = R[j++];
            }
        }
        while (i < L.size()) a[k++] = L[i++];
        while (j < R.size()) a[k++] = R[j++];
    }

    static void mergeSortRekursif(vector<Lagu> &a, int l, int r, SortMode mode) {
        if (l >= r) return;
        int m = l + (r - l) / 2;
        mergeSortRekursif(a, l, m, mode);
        mergeSortRekursif(a, m + 1, r, mode);
        gabung(a, l, m, r, mode);
    }

public:
    MusicRecommender() {
        muatDataDefault();
        bangunGraph();
    }

    void muatDataDefault() {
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

    void setDaftarLagu(const vector<Lagu> &daftarBaru) {
        db = daftarBaru;
        bangunGraph();
    }

    const vector<Lagu>& semuaLagu() const {
        return db;
    }

    int cariIndexById(int id) const {
        for (size_t i = 0; i < db.size(); ++i) {
            if (db[i].id == id) return static_cast<int>(i);
        }
        return -1;
    }

    static int hitungKemiripan(const Lagu &a, const Lagu &b) {
        int skor = 0;
        if (toLower(a.genre) == toLower(b.genre)) skor += 3;
        if (toLower(a.artis) == toLower(b.artis)) skor += 2;
        if (abs(a.tahun - b.tahun) <= 3) skor += 1;
        if (fabs(a.rating - b.rating) < 0.35) skor += 1;
        return skor;
    }

    void bangunGraph() {
        int n = static_cast<int>(db.size());
        adj.assign(n, {});
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                int w = hitungKemiripan(db[i], db[j]);
                if (w >= 3) {
                    adj[i].push_back({j, w});
                    adj[j].push_back({i, w});
                }
            }
        }
    }

    vector<vector<EdgeInfo>> ambilAdjacencyList() const {
        vector<vector<EdgeInfo>> res(db.size());
        for (size_t i = 0; i < adj.size(); ++i) {
            for (const auto &e : adj[i]) {
                res[i].push_back({e.first, db[e.first], e.second});
            }
        }
        return res;
    }

    // ================= SORTING =================
    vector<Lagu> urutkanLagu(SortMode mode) const {
        vector<Lagu> salinan = db;
        if (!salinan.empty()) {
            mergeSortRekursif(salinan, 0, static_cast<int>(salinan.size()) - 1, mode);
        }
        return salinan;
    }

    // ================= SEARCHING =================
    vector<Lagu> cariJudulLinear(const string &keyword) const {
        vector<Lagu> hasil;
        string key = toLower(keyword);
        for (const auto &l : db) {
            if (toLower(l.judul).find(key) != string::npos) {
                hasil.push_back(l);
            }
        }
        return hasil;
    }

    vector<Lagu> cariGenre(const string &genre) const {
        vector<Lagu> hasil;
        string key = toLower(genre);
        for (const auto &l : db) {
            if (toLower(l.genre) == key) {
                hasil.push_back(l);
            }
        }
        return hasil;
    }

    int binarySearchJudulTerurut(const vector<Lagu> &sortedByJudul, const string &exactJudul) const {
        int lo = 0;
        int hi = static_cast<int>(sortedByJudul.size()) - 1;
        string key = toLower(exactJudul);

        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            string cur = toLower(sortedByJudul[mid].judul);
            if (cur == key) return mid;
            if (cur < key) lo = mid + 1;
            else hi = mid - 1;
        }
        return -1;
    }

    // ================= GRAPH ALGORITHMS =================
    vector<HasilRekomendasi> rekomendasi(int indexLagu, int topN = 5) const {
        vector<HasilRekomendasi> hasil;
        if (indexLagu < 0 || indexLagu >= static_cast<int>(db.size())) return hasil;

        vector<pair<int, int>> tetangga = adj[indexLagu];
        sort(tetangga.begin(), tetangga.end(), [this](const pair<int, int> &a, const pair<int, int> &b) {
            if (a.second != b.second) return a.second > b.second;
            if (db[a.first].rating != db[b.first].rating) return db[a.first].rating > db[b.first].rating;
            return a.first < b.first;
        });

        int limit = min(topN, static_cast<int>(tetangga.size()));
        hasil.reserve(limit);
        for (int i = 0; i < limit; ++i) {
            hasil.push_back({db[tetangga[i].first], tetangga[i].second});
        }
        return hasil;
    }

    vector<ItemBFS> jelajahBFS(int startIdx, int maxLevel = 2) const {
        vector<ItemBFS> hasil;
        int n = static_cast<int>(db.size());
        if (startIdx < 0 || startIdx >= n || maxLevel < 1) return hasil;

        vector<int> level(n, -1);
        queue<int> q;
        level[startIdx] = 0;
        q.push(startIdx);

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            if (u != startIdx) {
                hasil.push_back({level[u], db[u]});
            }
            if (level[u] == maxLevel) continue;

            for (const auto &e : adj[u]) {
                int v = e.first;
                if (level[v] == -1) {
                    level[v] = level[u] + 1;
                    q.push(v);
                }
            }
        }
        return hasil;
    }

    HasilRute cariRuteDijkstra(int startIdx, int targetIdx) const {
        HasilRute hasil;
        int n = static_cast<int>(db.size());
        if (startIdx < 0 || startIdx >= n || targetIdx < 0 || targetIdx >= n) return hasil;

        vector<int> dist(n, INT_MAX);
        vector<int> prev(n, -1);
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

        dist[startIdx] = 0;
        pq.push({0, startIdx});

        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();

            if (d > dist[u]) continue;
            if (u == targetIdx) break;

            for (const auto &e : adj[u]) {
                int v = e.first;
                int cost = max(1, 8 - e.second);
                if (dist[u] != INT_MAX && dist[u] + cost < dist[v]) {
                    dist[v] = dist[u] + cost;
                    prev[v] = u;
                    pq.push({dist[v], v});
                }
            }
        }

        if (dist[targetIdx] == INT_MAX) return hasil;

        vector<int> jalur;
        for (int cur = targetIdx; cur != -1; cur = prev[cur]) {
            jalur.push_back(cur);
        }
        reverse(jalur.begin(), jalur.end());

        hasil.ditemukan = true;
        hasil.totalBiaya = dist[targetIdx];
        hasil.indeksJalur = jalur;
        for (int idx : jalur) {
            hasil.laguJalur.push_back(db[idx]);
        }
        return hasil;
    }
};

#endif // MUSIC_ENGINE_H