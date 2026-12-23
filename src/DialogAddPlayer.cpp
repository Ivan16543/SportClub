#include "DialogAddPlayer.h"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QPushButton>
#include <QMessageBox>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QLabel>
#include <utility>

DialogAddPlayer::DialogAddPlayer(QWidget* parent) : QDialog(parent) {
    setWindowTitle("Создание спортсмена");
    setMinimumWidth(390);
    auto* layout = new QVBoxLayout(this);
    auto* form = new QFormLayout();
    firstNameInput = new QLineEdit(this);
    lastNameInput = new QLineEdit(this);
    sportInput = new QListWidget(this);
    const std::pair<QString, QString> sports[] = {
        {"Футбол", "Football"}, {"Хоккей", "Hockey"}, {"Теннис", "Tennis"},
        {"Волейбол", "Volleyball"}, {"Плавание", "Swimming"}
    };
    for (const auto& sport : sports) {
        auto* item = new QListWidgetItem(sport.first, sportInput);
        item->setData(Qt::UserRole, sport.second);
    }
    sportInput->setSelectionMode(QAbstractItemView::NoSelection);
    for (int i = 0; i < sportInput->count(); ++i) {
        sportInput->item(i)->setFlags(sportInput->item(i)->flags() | Qt::ItemIsUserCheckable);
        sportInput->item(i)->setCheckState(Qt::Unchecked);
    }
    auto* validator = new QRegularExpressionValidator(
        QRegularExpression("^[\\p{L}][\\p{L}' -]{0,39}$"), this);
    firstNameInput->setValidator(validator);
    lastNameInput->setValidator(validator);
    firstNameInput->setPlaceholderText("Имя");
    lastNameInput->setPlaceholderText("Фамилия");
    form->addRow("Имя:", firstNameInput);
    form->addRow("Фамилия:", lastNameInput);
    layout->addLayout(form);
    layout->addWidget(new QLabel("Виды спорта (можно выбрать несколько):", this));
    layout->addWidget(sportInput);
    auto* btnOk = new QPushButton("Создать спортсмена", this);
    btnOk->setEnabled(false);
    auto updateCreateState = [this, btnOk]() {
        btnOk->setEnabled(!firstNameInput->text().trimmed().isEmpty()
                          && !lastNameInput->text().trimmed().isEmpty()
                          && !getSports().empty());
    };
    connect(firstNameInput, &QLineEdit::textChanged, this, [updateCreateState](const QString&) { updateCreateState(); });
    connect(lastNameInput, &QLineEdit::textChanged, this, [updateCreateState](const QString&) { updateCreateState(); });
    connect(sportInput, &QListWidget::itemChanged, this, [updateCreateState](QListWidgetItem*) { updateCreateState(); });
    updateCreateState();
    connect(btnOk, &QPushButton::clicked, this, [this]() {
        if (firstNameInput->text().trimmed().isEmpty() ||
            lastNameInput->text().trimmed().isEmpty()) {
            QMessageBox::warning(this, "Не заполнены данные", "Введите имя и фамилию спортсмена.");
            return;
        }
        if (getSports().empty()) {
            QMessageBox::warning(this, "Не выбран вид спорта", "Выберите хотя бы один вид спорта.");
            return;
        }
        accept();
    });
    layout->addWidget(btnOk);
}
QString DialogAddPlayer::getPlayerName() const {
    return firstNameInput->text().trimmed() + " " + lastNameInput->text().trimmed();
}
std::vector<std::string> DialogAddPlayer::getSports() const {
    std::vector<std::string> result;
    for (int i = 0; i < sportInput->count(); ++i)
        if (sportInput->item(i)->checkState() == Qt::Checked)
            result.push_back(sportInput->item(i)->data(Qt::UserRole).toString().toStdString());
    return result;
}
