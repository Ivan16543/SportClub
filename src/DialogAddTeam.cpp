#include "DialogAddTeam.h"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QListWidgetItem>
#include <QPushButton>
#include <QMessageBox>
#include <QInputDialog>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <algorithm>

DialogAddTeam::DialogAddTeam(const std::vector<std::shared_ptr<Athlete>>& availablePlayers,
                             QWidget* parent, QuickCreateCallback quickCreate)
    : QDialog(parent), available(availablePlayers), quickCreateCallback(std::move(quickCreate)) {
    setWindowTitle("Добавление новой команды");
    resize(450, 570);
    auto* layout = new QVBoxLayout(this);
    auto* form = new QFormLayout();
    nameInput = new QLineEdit(this);
    nameInput->setPlaceholderText("Например: City2026");
    nameInput->setValidator(new QRegularExpressionValidator(
        QRegularExpression("^[\\p{L}\\p{N}]+$"), this));
    sportInput = new QComboBox(this);
    sportInput->addItem("Футбол", "Football");
    sportInput->addItem("Хоккей", "Hockey");
    sportInput->addItem("Теннис", "Tennis");
    sportInput->addItem("Волейбол", "Volleyball");
    sportInput->addItem("Плавание", "Swimming");
    form->addRow("Название команды:", nameInput);
    form->addRow("Вид спорта:", sportInput);
    layout->addLayout(form);

    rosterHint = new QLabel(this);
    rosterHint->setWordWrap(true);
    layout->addWidget(rosterHint);
    layout->addWidget(new QLabel("Доступные спортсмены выбранного вида спорта:", this));
    playersList = new QListWidget(this);
    layout->addWidget(playersList);

    connect(sportInput, &QComboBox::currentTextChanged, this, [this](const QString&) {
        refreshPlayers();
    });
    sportInput->setCurrentIndex(0);
    refreshPlayers();

    auto* btnOk = new QPushButton("Создать команду", this);
    btnOk->setEnabled(false);
    auto updateCreateState = [this, btnOk]() {
        const int count = getPlayers().size();
        btnOk->setEnabled(!nameInput->text().trimmed().isEmpty()
                          && count >= requiredPlayers()
                          && count <= maxPlayers());
    };
    connect(nameInput, &QLineEdit::textChanged, this, [updateCreateState](const QString&) { updateCreateState(); });
    connect(playersList, &QListWidget::itemChanged, this, [updateCreateState](QListWidgetItem*) { updateCreateState(); });
    connect(sportInput, &QComboBox::currentTextChanged, this, [updateCreateState](const QString&) { updateCreateState(); });
    updateCreateState();
    connect(btnOk, &QPushButton::clicked, this, [this]() {
        if (nameInput->text().trimmed().isEmpty()) {
            QMessageBox::warning(this, "Ошибка", "Введите название команды.");
            return;
        }
        if (getPlayers().size() < requiredPlayers()) {
            QMessageBox::warning(this, "Недостаточно спортсменов",
                QString("Требуется минимум %1 спортсмен(ов). Выбрано: %2.")
                .arg(requiredPlayers()).arg(getPlayers().size()));
            return;
        }
        if (getPlayers().size() > maxPlayers()) {
            QMessageBox::warning(this, "Слишком большой состав",
                QString("Максимум для этого вида спорта: %1 спортсмен(ов).").arg(maxPlayers()));
            return;
        }
        accept();
    });
    layout->addWidget(btnOk);
}

void DialogAddTeam::refreshPlayers() {
    playersList->clear();
    const std::string selectedSport = sportInput->currentData().toString().toStdString();
    for (const auto& athlete : available) {
        const auto sports = athlete->getSports();
        if (std::find(sports.begin(), sports.end(), selectedSport) != sports.end()
            && athlete->getTeam(selectedSport).empty()) {
            auto* item = new QListWidgetItem(QString::fromStdString(athlete->getName()));
            item->setFlags(item->flags() | Qt::ItemIsUserCheckable);
            item->setCheckState(Qt::Unchecked);
            playersList->addItem(item);
        }
    }
    rosterHint->setText(QString("Состав команды: минимум %1, максимум %2 игроков.")
                        .arg(requiredPlayers()).arg(maxPlayers()));
}
int DialogAddTeam::requiredPlayers() const {
    const QString sport = sportInput->currentData().toString();
    if (sport == "Football") return 11;
    if (sport == "Hockey" || sport == "Volleyball") return 6;
    return 1;
}
int DialogAddTeam::maxPlayers() const {
    const QString sport = sportInput->currentData().toString();
    if (sport == "Football") return 23;
    if (sport == "Hockey") return 20;
    if (sport == "Volleyball") return 14;
    return 1;
}
QString DialogAddTeam::getTeamName() const { return nameInput->text().trimmed(); }
QString DialogAddTeam::getSportType() const { return sportInput->currentData().toString(); }
QStringList DialogAddTeam::getPlayers() const {
    QStringList selected;
    for (int i = 0; i < playersList->count(); ++i)
        if (playersList->item(i)->checkState() == Qt::Checked) selected << playersList->item(i)->text();
    return selected;
}
