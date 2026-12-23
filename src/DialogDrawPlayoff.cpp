#include "DialogDrawPlayoff.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <algorithm>
#include <random>

DialogDrawPlayoff::DialogDrawPlayoff(const std::vector<std::shared_ptr<Team>>& teams, QWidget* parent)
    : QDialog(parent), allTeams(teams) {
    setWindowTitle("Слепая жеребьевка Плей-офф");
    resize(500, 400);

    // Разбиваем команды на корзины (поровну)
    std::sort(allTeams.begin(), allTeams.end(), [](auto a, auto b) {
        return a->getPoints() > b->getPoints();
    });
    
    int half = allTeams.size() / 2;
    for (int i = 0; i < allTeams.size(); ++i) {
        if (i < half) basket1.push_back(allTeams[i]);
        else basket2.push_back(allTeams[i]);
    }

    auto* layout = new QVBoxLayout(this);

    // Выбор пары
    auto* topLayout = new QHBoxLayout();
    topLayout->addWidget(new QLabel("Формируем пару №:"));
    pairSelector = new QComboBox();
    for (int i = 1; i <= basket1.size(); ++i) {
        pairSelector->addItem(QString("Пара %1").arg(i));
    }
    topLayout->addWidget(pairSelector);
    layout->addLayout(topLayout);

    // Поле для первой команды (из Корзины 1)
    auto* row1 = new QHBoxLayout();
    row1->addWidget(new QLabel("Команда 1 (Корзина 1):"));
    labelTeam1 = new QLabel("???");
    labelTeam1->setStyleSheet("font-weight: bold; color: #89b4fa;");
    row1->addWidget(labelTeam1);
    btnDraw1 = new QPushButton("Вытянуть");
    connect(btnDraw1, &QPushButton::clicked, this, [this]() { drawTeam(0); });
    row1->addWidget(btnDraw1);
    layout->addLayout(row1);

    // Поле для второй команды (из Корзины 2)
    auto* row2 = new QHBoxLayout();
    row2->addWidget(new QLabel("Команда 2 (Корзина 2):"));
    labelTeam2 = new QLabel("???");
    labelTeam2->setStyleSheet("font-weight: bold; color: #f9e2af;");
    row2->addWidget(labelTeam2);
    btnDraw2 = new QPushButton("Вытянуть");
    connect(btnDraw2, &QPushButton::clicked, this, [this]() { drawTeam(1); });
    row2->addWidget(btnDraw2);
    layout->addLayout(row2);

    // Кнопка подтверждения пары
    btnConfirmPair = new QPushButton("Зафиксировать пару");
    btnConfirmPair->setEnabled(false);
    connect(btnConfirmPair, &QPushButton::clicked, this, [this]() {
        int t1_idx = -1, t2_idx = -1;
        QString name1 = labelTeam1->text();
        QString name2 = labelTeam2->text();

        for (size_t i = 0; i < allTeams.size(); ++i) {
            if (allTeams[i]->getName() == name1.toStdString()) t1_idx = i;
            if (allTeams[i]->getName() == name2.toStdString()) t2_idx = i;
        }

        if (t1_idx != -1 && t2_idx != -1) {
            matches.push_back({t1_idx, t2_idx});
        }

        // Сброс интерфейса для следующей пары
        labelTeam1->setText("???");
        labelTeam2->setText("???");
        btnDraw1->setEnabled(true);
        btnDraw2->setEnabled(true);
        btnConfirmPair->setEnabled(false);
        pairSelector->removeItem(0);

        if (pairSelector->count() == 0) {
            accept(); // Все пары сформированы
        }
    });
    layout->addWidget(btnConfirmPair);

    // Кнопка отмены
    auto* btnCancel = new QPushButton("Отмена");
    connect(btnCancel, &QPushButton::clicked, this, &QDialog::reject);
    layout->addWidget(btnCancel);

    // Начальное обновление
    updateUI();
}

void DialogDrawPlayoff::drawTeam(int basketIndex) {
    auto& basket = (basketIndex == 0) ? basket1 : basket2;
    if (basket.empty()) return;

    // Случайный выбор команды
    std::random_device rd;
    std::mt19937 g(rd());
    std::uniform_int_distribution<size_t> dist(0, basket.size() - 1);
    size_t idx = dist(g);

    auto team = basket[idx];
    
    // Показываем имя
    if (basketIndex == 0) {
        labelTeam1->setText(QString::fromStdString(team->getName()));
        btnDraw1->setEnabled(false);
    } else {
        labelTeam2->setText(QString::fromStdString(team->getName()));
        btnDraw2->setEnabled(false);
    }

    // Удаляем из корзины, чтобы не выпала снова
    basket.erase(basket.begin() + idx);

    // Если обе команды вытянуты, разрешаем зафиксировать
    if (!btnDraw1->isEnabled() && !btnDraw2->isEnabled()) {
        btnConfirmPair->setEnabled(true);
    }
}

void DialogDrawPlayoff::updateUI() {
    // Здесь можно добавить обновление, если нужно
}

std::vector<std::pair<int, int>> DialogDrawPlayoff::getMatches() const {
    return matches;
}