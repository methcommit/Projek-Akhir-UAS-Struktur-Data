#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QHeaderView>
#include <QStringList>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent) {
    setupUI();
    isiTabelLagu(engine.semuaLagu());
    isiComboLagu();
}

void MainWindow::setupUI() {
    setWindowTitle("Sistem Rekomendasi Musik - Visualisasi Qt");
    resize(1020, 640);

    QWidget *central = new QWidget(this);
    setCentralWidget(central);

    QVBoxLayout *mainLayout = new QVBoxLayout(central);

    // --- Panel Atas: Tampil Semua, Urutkan, dan Cari ---
    QGroupBox *groupKontrol = new QGroupBox("Daftar Lagu, Sorting & Searching", this);
    QHBoxLayout *kontrolLayout = new QHBoxLayout(groupKontrol);

    QPushButton *btnSemua = new QPushButton("Tampilkan Semua", this);

    comboSort = new QComboBox(this);
    comboSort->addItem("Rating (Tinggi - Rendah)");
    comboSort->addItem("Tahun (Lama - Baru)");
    comboSort->addItem("Judul (A - Z)");
    QPushButton *btnUrut = new QPushButton("Urutkan (Merge Sort)", this);

    comboModeCari = new QComboBox(this);
    comboModeCari->addItem("Judul (Linear Search)");
    comboModeCari->addItem("Genre (Linear Search)");
    comboModeCari->addItem("Judul Persis (Binary Search)");

    inputCari = new QLineEdit(this);
    inputCari->setPlaceholderText("Ketik judul atau genre...");
    QPushButton *btnCari = new QPushButton("Cari", this);

    kontrolLayout->addWidget(btnSemua);
    kontrolLayout->addWidget(comboSort);
    kontrolLayout->addWidget(btnUrut);
    kontrolLayout->addWidget(comboModeCari);
    kontrolLayout->addWidget(inputCari);
    kontrolLayout->addWidget(btnCari);

    mainLayout->addWidget(groupKontrol);

    // --- Tengah: Tabel Lagu ---
    tabelLagu = new QTableWidget(this);
    tabelLagu->setColumnCount(6);
    tabelLagu->setHorizontalHeaderLabels({"ID", "Judul", "Artis", "Genre", "Tahun", "Rating"});
    tabelLagu->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tabelLagu->setSelectionBehavior(QAbstractItemView::SelectRows);
    tabelLagu->setEditTriggers(QAbstractItemView::NoEditTriggers);
    mainLayout->addWidget(tabelLagu, 2);

    // --- Bawah: Algoritma Graph (Rekomendasi, BFS, Dijkstra) ---
    QGroupBox *groupGraph = new QGroupBox("Algoritma Graph (Rekomendasi, BFS & Rute Dijkstra)", this);
    QVBoxLayout *graphLayout = new QVBoxLayout(groupGraph);

    QHBoxLayout *pilihLayout = new QHBoxLayout();
    comboLaguAsal = new QComboBox(this);
    comboLaguTujuan = new QComboBox(this);

    QPushButton *btnRek = new QPushButton("Rekomendasi Mirip", this);
    QPushButton *btnBFS = new QPushButton("Jelajah BFS", this);
    QPushButton *btnDijkstra = new QPushButton("Cari Rute Dijkstra", this);

    pilihLayout->addWidget(new QLabel("Lagu Asal:", this));
    pilihLayout->addWidget(comboLaguAsal, 1);
    pilihLayout->addWidget(new QLabel("Tujuan (Dijkstra):", this));
    pilihLayout->addWidget(comboLaguTujuan, 1);
    pilihLayout->addWidget(btnRek);
    pilihLayout->addWidget(btnBFS);
    pilihLayout->addWidget(btnDijkstra);

    labelInfoHasil = new QLabel("Hasil algoritma akan muncul di bawah ini.", this);
    listHasil = new QListWidget(this);

    graphLayout->addLayout(pilihLayout);
    graphLayout->addWidget(labelInfoHasil);
    graphLayout->addWidget(listHasil, 1);

    mainLayout->addWidget(groupGraph, 1);

    // --- Koneksi Tombol ---
    connect(btnSemua, &QPushButton::clicked, this, &MainWindow::onTampilSemua);
    connect(btnUrut, &QPushButton::clicked, this, &MainWindow::onUrutkan);
    connect(btnCari, &QPushButton::clicked, this, &MainWindow::onCari);
    connect(inputCari, &QLineEdit::returnPressed, this, &MainWindow::onCari);
    connect(btnRek, &QPushButton::clicked, this, &MainWindow::onRekomendasi);
    connect(btnBFS, &QPushButton::clicked, this, &MainWindow::onBFS);
    connect(btnDijkstra, &QPushButton::clicked, this, &MainWindow::onDijkstra);
}

void MainWindow::isiTabelLagu(const std::vector<Lagu> &data) {
    tabelLagu->setRowCount(static_cast<int>(data.size()));
    for (int i = 0; i < static_cast<int>(data.size()); ++i) {
        const Lagu &l = data[i];
        tabelLagu->setItem(i, 0, new QTableWidgetItem(QString::number(l.id)));
        tabelLagu->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(l.judul)));
        tabelLagu->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(l.artis)));
        tabelLagu->setItem(i, 3, new QTableWidgetItem(QString::fromStdString(l.genre)));
        tabelLagu->setItem(i, 4, new QTableWidgetItem(QString::number(l.tahun)));
        tabelLagu->setItem(i, 5, new QTableWidgetItem(QString::number(l.rating, 'f', 1)));
    }
}

void MainWindow::isiComboLagu() {
    comboLaguAsal->clear();
    comboLaguTujuan->clear();
    const auto &semua = engine.semuaLagu();
    for (int i = 0; i < static_cast<int>(semua.size()); ++i) {
        QString label = QString("%1 - %2 (%3)")
        .arg(semua[i].id)
            .arg(QString::fromStdString(semua[i].judul))
            .arg(QString::fromStdString(semua[i].artis));
        comboLaguAsal->addItem(label, i);
        comboLaguTujuan->addItem(label, i);
    }
    if (comboLaguTujuan->count() > 1) {
        comboLaguTujuan->setCurrentIndex(1);
    }
}

void MainWindow::onTampilSemua() {
    isiTabelLagu(engine.semuaLagu());
    labelInfoHasil->setText("Menampilkan seluruh lagu.");
}

void MainWindow::onUrutkan() {
    SortMode mode = SortMode::RatingDesc;
    if (comboSort->currentIndex() == 1) mode = SortMode::TahunAsc;
    else if (comboSort->currentIndex() == 2) mode = SortMode::JudulAsc;

    isiTabelLagu(engine.urutkanLagu(mode));
    labelInfoHasil->setText("Tabel berhasil diurutkan dengan Merge Sort.");
}

void MainWindow::onCari() {
    std::string kw = inputCari->text().trimmed().toStdString();
    if (kw.empty()) {
        isiTabelLagu(engine.semuaLagu());
        labelInfoHasil->setText("Kata kunci kosong, menampilkan semua lagu.");
        return;
    }

    int mode = comboModeCari->currentIndex();
    if (mode == 0) {
        auto hasil = engine.cariJudulLinear(kw);
        isiTabelLagu(hasil);
        labelInfoHasil->setText(QString("Linear Search Judul \"%1\": ditemukan %2 lagu.")
                                    .arg(QString::fromStdString(kw))
                                    .arg(hasil.size()));
    } else if (mode == 1) {
        auto hasil = engine.cariGenre(kw);
        isiTabelLagu(hasil);
        labelInfoHasil->setText(QString("Linear Search Genre \"%1\": ditemukan %2 lagu.")
                                    .arg(QString::fromStdString(kw))
                                    .arg(hasil.size()));
    } else {
        auto sorted = engine.urutkanLagu(SortMode::JudulAsc);
        int idx = engine.binarySearchJudulTerurut(sorted, kw);
        if (idx == -1) {
            isiTabelLagu({});
            labelInfoHasil->setText(QString("Binary Search: judul persis \"%1\" tidak ditemukan.")
                                        .arg(QString::fromStdString(kw)));
        } else {
            isiTabelLagu({sorted[idx]});
            labelInfoHasil->setText(QString("Binary Search: judul \"%1\" ditemukan.")
                                        .arg(QString::fromStdString(kw)));
        }
    }
}

void MainWindow::onRekomendasi() {
    listHasil->clear();
    int idx = comboLaguAsal->currentData().toInt();
    auto rek = engine.rekomendasi(idx, 5);

    QString judulAsal = QString::fromStdString(engine.semuaLagu()[idx].judul);
    labelInfoHasil->setText(QString("Rekomendasi untuk \"%1\":").arg(judulAsal));

    if (rek.empty()) {
        listHasil->addItem("Tidak ada lagu mirip (skor kemiripan < 3).");
        return;
    }
    for (size_t i = 0; i < rek.size(); ++i) {
        const auto &item = rek[i];
        QString teks = QString("%1. %2 - %3 [%4, %5, Rating %6] | Skor Kemiripan: %7")
                           .arg(i + 1)
                           .arg(QString::fromStdString(item.lagu.judul))
                           .arg(QString::fromStdString(item.lagu.artis))
                           .arg(QString::fromStdString(item.lagu.genre))
                           .arg(item.lagu.tahun)
                           .arg(item.lagu.rating, 0, 'f', 1)
                           .arg(item.skorKemiripan);
        listHasil->addItem(teks);
    }
}

void MainWindow::onBFS() {
    listHasil->clear();
    int idx = comboLaguAsal->currentData().toInt();
    auto bfsRes = engine.jelajahBFS(idx, 2);

    QString judulAsal = QString::fromStdString(engine.semuaLagu()[idx].judul);
    labelInfoHasil->setText(QString("Jelajah BFS (maks level 2) dari \"%1\":").arg(judulAsal));

    if (bfsRes.empty()) {
        listHasil->addItem("Tidak ada tetangga terhubung pada graph.");
        return;
    }
    for (const auto &item : bfsRes) {
        QString teks = QString("Level %1: %2 - %3 (%4)")
        .arg(item.level)
            .arg(QString::fromStdString(item.lagu.judul))
            .arg(QString::fromStdString(item.lagu.artis))
            .arg(QString::fromStdString(item.lagu.genre));
        listHasil->addItem(teks);
    }
}

void MainWindow::onDijkstra() {
    listHasil->clear();
    int asal = comboLaguAsal->currentData().toInt();
    int tujuan = comboLaguTujuan->currentData().toInt();

    auto rute = engine.cariRuteDijkstra(asal, tujuan);
    if (!rute.ditemukan) {
        labelInfoHasil->setText("Tidak ada rute yang menghubungkan kedua lagu.");
        listHasil->addItem("Rute tidak ditemukan.");
        return;
    }

    QStringList alur;
    for (const auto &l : rute.laguJalur) {
        alur << QString::fromStdString(l.judul);
    }

    labelInfoHasil->setText(QString("Rute Dijkstra (Total Biaya: %1):").arg(rute.totalBiaya));
    listHasil->addItem(alur.join("  ->  "));
}