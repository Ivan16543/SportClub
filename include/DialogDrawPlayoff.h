#pragma once
#include <QDialog>
#include <QLabel>
#include <QPushButton>
#include <QComboBox>
#include <vector>
#include <memory>
#include "Team.h"

class DialogDrawPlayoff : public QDialog {
    Q_OBJECT
public:
    explicit DialogDrawPlayoff(const std::vector<std::shared_ptr<Team>>& teams, QWidget* parent = nullptr);
    
    // Возвращает список пар (индексы команд)
    std::vector<std::pair<int, int>> getMatches() const;

private:
    // Команды, разбитые на корзины
    std::vector<std::shared_ptr<Team>> basket1; // Сеяные
    std::vector<std::shared_ptr<Team>> basket2; // Несеяные
    std::vector<std::shared_ptr<Team>> allTeams;
    
    std::vector<std::pair<int, int>> matches;

    // UI элементы
    QComboBox* pairSelector; // Выбор, какую пару формируем (Пара 1, Пара 2...)
    QLabel* labelTeam1;
    QLabel* labelTeam2;
    QPushButton* btnDraw1;
    QPushButton* btnDraw2;
    QPushButton* btnConfirmPair;

    void updateUI();
    void drawTeam(int basketIndex); // 0 - первая корзина, 1 - вторая
};