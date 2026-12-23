#include "DialogCreateTournament.h"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QPushButton>
#include <QLabel>
#include <QMessageBox>
#include <QRegularExpression>
#include <QDate>
#include <QStringList>
#include <QRegularExpressionValidator>

DialogCreateTournament::DialogCreateTournament(const std::map<std::string, int>& counts, QWidget* parent) : QDialog(parent), teamCounts(counts) {
    setWindowTitle("Создание турнира");
    resize(450, 350);
    auto* layout = new QVBoxLayout(this);
    auto* form = new QFormLayout();

    nameInput = new QLineEdit();
    dateInput = new QLineEdit();
    dateInput->setPlaceholderText("Например: 12.11.2026-12.12.2026");
    QRegularExpression rx("^[0-9\\.\\-]*$");
    dateInput->setValidator(new QRegularExpressionValidator(rx, this));

    sportInput = new QComboBox();
    sportInput->addItem("Футбол", "Football");
    sportInput->addItem("Хоккей", "Hockey");
    sportInput->addItem("Теннис", "Tennis");
    sportInput->addItem("Волейбол", "Volleyball");
    sportInput->addItem("Плавание", "Swimming");
    
    numTeamsInput = new QSpinBox();
    numTeamsInput->setRange(2, 16);
    numTeamsInput->setValue(8);
    numTeamsInput->setButtonSymbols(QAbstractSpinBox::UpDownArrows);
    numTeamsInput->setKeyboardTracking(false);
    numTeamsInput->setStyleSheet(R"(
        QSpinBox { background:#17263b; color:#e7effb; border:1px solid #3b5d82;
                   border-radius:7px; padding:6px 30px 6px 10px; min-height:24px; }
        QSpinBox::up-button, QSpinBox::down-button {
            subcontrol-origin:border; width:24px; background:#245b96;
            border-left:1px solid #3979b8;
        }
        QSpinBox::up-button { subcontrol-position:top right; border-top-right-radius:6px; }
        QSpinBox::down-button { subcontrol-position:bottom right; border-bottom-right-radius:6px; }
        QSpinBox::up-button:hover, QSpinBox::down-button:hover { background:#3176b8; }
        QSpinBox::up-arrow { image:none; width:0; height:0; border-left:5px solid transparent;
                             border-right:5px solid transparent; border-bottom:6px solid #ffffff; }
        QSpinBox::down-arrow { image:none; width:0; height:0; border-left:5px solid transparent;
                               border-right:5px solid transparent; border-top:6px solid #ffffff; }
    )");
    
    formatInput = new QComboBox();
    formatInput->addItems({"Круговая", "Плей-офф", "Смешанная"});

    form->addRow("Название турнира:", nameInput);
    form->addRow("Дата проведения:", dateInput);
    form->addRow("Вид спорта:", sportInput);
    form->addRow("Количество команд:", numTeamsInput);
    form->addRow("Формат:", formatInput);
    layout->addLayout(form);

    availabilityLabel = new QLabel(this);
    availabilityLabel->setWordWrap(true);
    layout->addWidget(availabilityLabel);

    auto* btn = new QPushButton("Создать");
    btn->setEnabled(false);
    auto updateCreateState = [this, btn]() {
        const QString name = nameInput->text().trimmed();
        const QStringList dates = dateInput->text().split("-");
        bool validDates = false;
        if (dates.size() == 2) {
            const QDate start = QDate::fromString(dates[0], "dd.MM.yyyy");
            const QDate end = QDate::fromString(dates[1], "dd.MM.yyyy");
            validDates = start.isValid() && end.isValid() && end >= start;
        }
        const std::string sport = sportInput->currentData().toString().toStdString();
        const auto it = teamCounts.find(sport);
        const int available = it == teamCounts.end() ? 0 : it->second;
        const int requested = numTeamsInput->value();
        const bool playoffCountValid = formatInput->currentIndex() != 1 || requested == 8 || requested == 16;
        const bool mixedCountValid = formatInput->currentIndex() != 2 || (requested >= 8 && requested <= 16);
        const bool enoughTeams = available >= requested;
        if (!playoffCountValid) {
            availabilityLabel->setText("Для плей-офф выберите 8 или 16 команд.");
        } else if (!mixedCountValid) {
            availabilityLabel->setText("Для смешанного формата выберите от 8 до 16 команд.");
        } else {
            availabilityLabel->setText(enoughTeams
                ? QString("Доступно команд для выбранного вида спорта: %1. Команд для турнира достаточно.").arg(available)
                : QString("Недостаточно команд для создания турнира: доступно %1, выбрано %2.").arg(available).arg(requested));
        }
        availabilityLabel->setStyleSheet(enoughTeams && playoffCountValid && mixedCountValid
            ? "color: #2e7d52;" : "color: #b94a48;");
        btn->setEnabled(!name.isEmpty() && validDates
                        && !sportInput->currentText().isEmpty()
                        && !formatInput->currentText().isEmpty()
                        && requested >= 2 && enoughTeams && playoffCountValid && mixedCountValid);
    };
    connect(nameInput, &QLineEdit::textChanged, this, [updateCreateState](const QString&) { updateCreateState(); });
    connect(dateInput, &QLineEdit::textChanged, this, [updateCreateState](const QString&) { updateCreateState(); });
    connect(sportInput, &QComboBox::currentTextChanged, this, [updateCreateState](const QString&) { updateCreateState(); });
    connect(formatInput, &QComboBox::currentTextChanged, this, [updateCreateState](const QString&) { updateCreateState(); });
    connect(numTeamsInput, QOverload<int>::of(&QSpinBox::valueChanged), this, [updateCreateState](int) { updateCreateState(); });
    updateCreateState();
    connect(btn, &QPushButton::clicked, this, [this]() {
        // Повторная проверка формата даты перед закрытием окна.
        QString dateStr = dateInput->text();
        QRegularExpression dateRegex("^(\\d{2}\\.\\d{2}\\.\\d{4})-(\\d{2}\\.\\d{2}\\.\\d{4})$");
        if (!dateRegex.match(dateStr).hasMatch()) {
            QMessageBox::warning(this, "Ошибка ввода", "Введите дату в формате: ДД.ММ.ГГГГ-ДД.ММ.ГГГГ");
            return;
        }
        
        // Если проверки пройдены, закрываем окно (создание происходит в MainWindow)
        accept();
    });
    layout->addWidget(btn);
}

// ... геттеры остаются без изменений ...
QString DialogCreateTournament::getName() const { return nameInput->text(); }
QString DialogCreateTournament::getDate() const { return dateInput->text(); }
QString DialogCreateTournament::getSport() const { return sportInput->currentData().toString(); }
int DialogCreateTournament::getNumTeams() const { return numTeamsInput->value(); }
int DialogCreateTournament::getFormat() const { return formatInput->currentIndex(); }