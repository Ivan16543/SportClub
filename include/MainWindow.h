#pragma once
#include <QMainWindow>
#include "ClubManager.h"

class QComboBox;
class QTableWidget;
class QTextEdit;
class QTabWidget;
class QPushButton;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);
private slots:
    void onSimulateGroups();
    void onStartPlayoff();
    void updateUI();
private:
    void setupUi();
    ClubManager manager;
    QTabWidget* tabs;
    QComboBox* sportSelector;
    QComboBox* teamSportSelector;
    QComboBox* playerSportSelector;
    QTableWidget* teamsTable;
    QTableWidget* playersTable;
    QTableWidget* tournamentTable;
    QTableWidget* winnersTable;
    QTableWidget* athleteRatingTable;
    QTextEdit* logBox;
    QPushButton* btnSimGroups;
    QPushButton* btnPlayoff;
};