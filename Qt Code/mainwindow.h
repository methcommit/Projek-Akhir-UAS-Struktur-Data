#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QComboBox>
#include <QLineEdit>
#include <QPushButton>
#include <QListWidget>
#include <QLabel>
#include <vector>
#include "music_engine.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override = default;

private slots:
    void onTampilSemua();
    void onUrutkan();
    void onCari();
    void onRekomendasi();
    void onBFS();
    void onDijkstra();

private:
    MusicRecommender engine;

    // Widget UI
    QTableWidget *tabelLagu;
    QComboBox *comboSort;
    QComboBox *comboModeCari;
    QLineEdit *inputCari;
    QComboBox *comboLaguAsal;
    QComboBox *comboLaguTujuan;
    QListWidget *listHasil;
    QLabel *labelInfoHasil;

    void setupUI();
    void isiTabelLagu(const std::vector<Lagu> &data);
    void isiComboLagu();
};

#endif // MAINWINDOW_H