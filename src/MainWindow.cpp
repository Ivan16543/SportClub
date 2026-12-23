#include "MainWindow.h"
#include "DialogAddTeam.h"
#include "DialogAddPlayer.h"
#include "DialogCreateTournament.h"
#include "DialogDrawPlayoff.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QComboBox>
#include <QLineEdit>
#include <QPushButton>
#include <QTableWidget>
#include <QTextEdit>
#include <QLabel>
#include <QTabWidget>
#include <QHeaderView>
#include <QMessageBox>
#include <QInputDialog>
#include <QDialog>
#include <QFormLayout>
#include <QDialogButtonBox>
#include <QTextBrowser>
#include <QSizePolicy>
#include <QPainter>
#include <QPainterPath>
#include <QFontMetrics>
#include <QPolygonF>
#include <QFrame>
#include <QStringList>
#include <QDate>
#include <QMap>
#include <QCoreApplication>
#include <algorithm>
#include <map>

namespace {
class PlayoffBracketView final : public QWidget {
public:
    PlayoffBracketView(std::vector<std::vector<PlayoffMatchDisplay>> rounds,
                       bool hasThirdPlace, PlayoffMatchDisplay thirdPlace,
                       QWidget* parent = nullptr)
        : QWidget(parent), rounds_(std::move(rounds)), hasThirdPlace_(hasThirdPlace), thirdPlace_(std::move(thirdPlace)) {
        setMinimumSize(900, 700);
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    }

protected:
    void paintEvent(QPaintEvent*) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        p.fillRect(rect(), QColor("#07162f"));
        const int baseCount = rounds_.empty() ? 1 : static_cast<int>(rounds_.front().size());
        const int availableHeight = std::max(520, height() - 150);
        bodyHeight_ = std::min(availableHeight, std::max(520, baseCount * 68));
        const int dynamicColumnWidth = rounds_.empty() ? width() - 56 : (width() - 56) / static_cast<int>(rounds_.size());
        const int dynamicCardWidth = std::min(224, dynamicColumnWidth - 48);
        p.setPen(QColor("#eaf2ff"));
        QFont titleFont("Segoe UI", 17, QFont::DemiBold);
        p.setFont(titleFont);
        p.drawText(QRect(0, 12, width(), 34), Qt::AlignCenter, "СЕТКА ПЛЕЙ-ОФФ");

        if (rounds_.empty()) return;
        const QStringList names16 = {"1/8 ФИНАЛА", "1/4 ФИНАЛА", "ПОЛУФИНАЛЫ", "ФИНАЛ"};
        const int roundOffset = 4 - static_cast<int>(rounds_.size());
        QFont headerFont("Segoe UI", 9, QFont::DemiBold);
        p.setFont(headerFont);
        p.setPen(QColor("#9bb9dc"));
        for (size_t r = 0; r < rounds_.size(); ++r) {
            const int x = margin_ + static_cast<int>(r) * dynamicColumnWidth;
            const int labelIndex = std::clamp(roundOffset + static_cast<int>(r), 0, 3);
            p.drawText(QRect(x, bodyTop_ - 28, dynamicCardWidth, 22), Qt::AlignCenter, names16[labelIndex]);
        }

        // Сначала рисуем соединительные линии, чтобы они оставались позади карточек.
        QPen connectorPen(QColor("#398bd6"), 2, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
        p.setPen(connectorPen);
        for (size_t r = 0; r + 1 < rounds_.size(); ++r) {
            const int x1 = margin_ + static_cast<int>(r) * dynamicColumnWidth + dynamicCardWidth + 5;
            const int x2 = margin_ + static_cast<int>(r + 1) * dynamicColumnWidth - 8;
            const int xm = (x1 + x2) / 2;
            const size_t sourceCount = rounds_[r].size();
            const size_t targetCount = rounds_[r + 1].size();
            for (size_t target = 0; target < targetCount; ++target) {
                const size_t first = target * 2;
                const size_t second = first + 1;
                const int y1 = matchCenter(r, first);
                const int y2 = matchCenter(r, second);
                const int yt = matchCenter(r + 1, target);
                p.drawLine(x1, y1, xm, y1);
                p.drawLine(x1, y2, xm, y2);
                p.drawLine(xm, y1, xm, y2);
                drawArrow(p, QPoint(xm, yt), QPoint(x2, yt));
            }
        }

        if (hasThirdPlace_ && rounds_.size() >= 2) {
            const size_t semiRound = rounds_.size() - 2;
            const int x1 = margin_ + static_cast<int>(semiRound) * dynamicColumnWidth + dynamicCardWidth + 5;
            const int x2 = margin_ + static_cast<int>(semiRound + 1) * dynamicColumnWidth - 8;
            const int xm = (x1 + x2) / 2;
            const int thirdY = bodyTop_ + static_cast<int>(bodyHeight_ * 0.87);
            for (size_t i = 0; i < rounds_[semiRound].size(); ++i) {
                const int sourceY = matchCenter(semiRound, i);
                p.drawLine(x1, sourceY, xm, sourceY);
                p.drawLine(xm, sourceY, xm, thirdY);
                drawArrow(p, QPoint(xm, thirdY), QPoint(x2, thirdY));
            }
        }

        // Карточки раундов.
        for (size_t r = 0; r < rounds_.size(); ++r) {
            for (size_t i = 0; i < rounds_[r].size(); ++i) {
                const auto& match = rounds_[r][i];
                const int x = margin_ + static_cast<int>(r) * dynamicColumnWidth;
                const int center = matchCenter(r, i);
                drawTeam(p, x, center - 31, match.teamA, match.scoreA, match.teamAWinner, dynamicCardWidth);
                drawTeam(p, x, center + 3, match.teamB, match.scoreB, !match.teamAWinner, dynamicCardWidth);
            }
        }

        if (hasThirdPlace_ && !rounds_.empty()) {
            const int x = margin_ + static_cast<int>(rounds_.size() - 1) * dynamicColumnWidth;
            const int center = bodyTop_ + static_cast<int>(bodyHeight_ * 0.87);
            p.setFont(headerFont);
            p.setPen(QColor("#9bb9dc"));
            p.drawText(QRect(x, center - 62, dynamicCardWidth, 18), Qt::AlignCenter, "ЗА 3-Е МЕСТО");
            drawTeam(p, x, center - 31, thirdPlace_.teamA, thirdPlace_.scoreA, thirdPlace_.teamAWinner, dynamicCardWidth);
            drawTeam(p, x, center + 3, thirdPlace_.teamB, thirdPlace_.scoreB, !thirdPlace_.teamAWinner, dynamicCardWidth);
        }

        p.setPen(QColor("#e5bd63"));
        p.setBrush(QColor("#17365c"));
        QRect championRect(margin_, bodyTop_ + bodyHeight_ + 20, width() - margin_ * 2, 42);
        p.drawRoundedRect(championRect, 10, 10);
        p.setFont(QFont("Segoe UI", 10, QFont::DemiBold));
        p.setPen(QColor("#f0cf82"));
        p.drawText(championRect, Qt::AlignCenter, "ИТОГИ ТУРНИРА — ПОБЕДИТЕЛЬ УКАЗАН В ФИНАЛЕ");
    }

private:
    int matchCenter(size_t round, size_t index) const {
        const size_t count = rounds_[round].size();
        return bodyTop_ + static_cast<int>((static_cast<double>(index) + 0.5) * bodyHeight_ / count);
    }

    void drawArrow(QPainter& p, const QPoint& from, const QPoint& to) const {
        p.drawLine(from, to);
        const QPointF tip(to);
        QPolygonF head;
        head << tip << QPointF(to.x() - 8, to.y() - 4) << QPointF(to.x() - 8, to.y() + 4);
        p.save();
        p.setPen(Qt::NoPen);
        p.setBrush(QColor("#55aaff"));
        p.drawPolygon(head);
        p.restore();
    }

    void drawTeam(QPainter& p, int x, int y, const std::string& name, int score, bool winner, int cardWidth) const {
        const QRect nameRect(x, y, cardWidth - 36, 28);
        const QColor fill = winner ? QColor("#164b7d") : QColor("#14243b");
        const QColor border = winner ? QColor("#e5bd63") : QColor("#29415f");
        const QColor text = winner ? QColor("#fff0c7") : QColor("#7186a4");
        p.setPen(QPen(border, 1));
        p.setBrush(fill);
        p.drawRoundedRect(nameRect, 9, 9);
        p.setPen(text);
        p.setFont(QFont("Segoe UI", 9, winner ? QFont::DemiBold : QFont::Normal));
        const QString teamName = QString::fromStdString(name);
        const QString shown = p.fontMetrics().elidedText(teamName, Qt::ElideRight, nameRect.width() - 18);
        p.drawText(nameRect.adjusted(10, 0, -8, 0), Qt::AlignVCenter | Qt::AlignLeft, shown);
        p.setFont(QFont("Segoe UI", 10, QFont::Bold));
        p.setPen(text);
        p.drawText(QRect(x + cardWidth - 32, y, 28, 28), Qt::AlignCenter, QString::number(score));
    }

    std::vector<std::vector<PlayoffMatchDisplay>> rounds_;
    bool hasThirdPlace_ = false;
    PlayoffMatchDisplay thirdPlace_;
    const int margin_ = 28;
    const int bodyTop_ = 88;
    int bodyHeight_ = 560;
};
}

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("SportClub — управление спортивным клубом");
    setStyleSheet(R"(
        QMainWindow, QWidget { background:#101b2d; color:#dce6f4; }
        QTabWidget::pane { border:1px solid #263a57; background:#142238; border-radius:10px; }
        QTabBar::tab { background:#1a2a43; color:#aebed3; padding:10px 20px; margin-right:4px; border-top-left-radius:8px; border-top-right-radius:8px; }
        QTabBar::tab:selected { background:#244b78; color:#fff; }
        QPushButton { background:#245b96; color:#f3f7ff; border:1px solid #3979b8; border-radius:8px; padding:9px 16px; }
        QPushButton:hover { background:#3176b8; }
        QPushButton:disabled { background:#263448; color:#65758b; border-color:#34445a; }
        QLineEdit,QComboBox,QTextEdit,QTextBrowser,QTableWidget { background:#17263b; color:#dce6f4; border:1px solid #30445f; border-radius:6px; selection-background-color:#285d91; }
        QHeaderView::section { background:#203752; color:#d9e8fb; padding:7px; border:0; }
        QTableWidget::item { padding:5px; }
    )");
    auto seed = [this](const std::string& sp,const std::string& club,const std::vector<std::string>& names){
        manager.addTeam(sp,club,"10.12.2026");
        for(const auto& n:names){ manager.addAthlete(n,{sp}); manager.addPlayerToTeam(n,sp,club); }
    };
    seed("Football","Реал Мадрид",{"Артём Волков","Максим Орлов","Илья Соколов","Даниил Крылов","Егор Миронов","Никита Фёдоров","Матвей Егоров","Кирилл Павлов","Роман Козлов","Лев Андреев","Тимур Беляев","Алексей Громов","Марк Захаров","Степан Новиков","Павел Морозов","Глеб Васильев","Ярослав Попов","Денис Лебедев","Владислав Семёнов","Антон Комаров","Михаил Зайцев","Сергей Белов","Олег Титов"});
    seed("Football","Манчестер Сити",{"Иван Смирнов","Андрей Волков","Артём Кузнецов","Михаил Фомин","Дмитрий Орехов","Николай Гусев","Виктор Жуков","Пётр Киселёв","Борис Макаров","Фёдор Сидоров","Константин Романов","Георгий Данилов","Вадим Захаров","Евгений Никитин","Савелий Мельников","Александр Баранов","Владимир Котов","Руслан Филиппов","Григорий Ковалёв","Тихон Павлов","Эдуард Белов","Арсений Мартынов","Лука Сергеев"});
    seed("Hockey","Нью-Йорк Рейнджерс",{"Александр Серов","Марк Климов","Денис Тарасов","Игорь Белов","Павел Сафонов","Роман Грачёв","Егор Лапин","Кирилл Суслов","Никита Фролов","Антон Бобров","Владимир Котов","Даниил Власов","Михаил Гончаров","Степан Кузьмин","Лев Королёв","Тимофей Жданов","Артём Логинов","Глеб Михайлов","Илья Савельев","Матвей Ершов"});
    seed("Hockey","Торонто Мейпл Лифс",{"Андрей Соколов","Максим Котов","Иван Фадеев","Дмитрий Серов","Евгений Белов","Роман Тихонов","Кирилл Минин","Олег Крылов","Георгий Волков","Фёдор Павлов","Лука Орлов","Никита Комаров","Пётр Смирнов","Вадим Егоров","Арсений Фомин","Тимур Зайцев","Марк Данилов","Ярослав Козлов","Сергей Новиков","Борис Лебедев"});
    seed("Volleyball","Зенит-Казань",{"Артём Миронов","Даниил Фёдоров","Максим Соколов","Илья Волков","Кирилл Орлов","Егор Павлов","Марк Белов","Никита Крылов","Роман Егоров","Лев Козлов","Тимур Смирнов","Павел Андреев","Глеб Титов","Иван Жуков"});
    seed("Volleyball","Перуджа",{"Алексей Морозов","Владислав Серов","Степан Фомин","Денис Котов","Михаил Киселёв","Антон Новиков","Олег Васильев","Ярослав Баранов","Фёдор Громов","Матвей Попов","Григорий Романов","Виктор Лебедев","Руслан Мельников","Савелий Данилов"});
    // Полностью обновлённые индивидуальные дисциплины: 16 клубов и 16 уникальных спортсменов.
    // До 16 команд в каждом командном виде спорта.
    const std::vector<std::string> footballClubs = {"Барселона","Атлетико Мадрид","Бавария","Боруссия Дортмунд","Пари Сен-Жермен","Ливерпуль","Арсенал","Челси","Манчестер Юнайтед","Ювентус","Интер","Милан","Наполи","Бенфика"};
    const std::vector<std::string> hockeyClubs = {"Бостон Брюинз","Монреаль Канадиенс","Эдмонтон Ойлерз","Колорадо Эвеланш","Вегас Голден Найтс","Тампа-Бэй Лайтнинг","Флорида Пантерз","Даллас Старз","Каролина Харрикейнз","Вашингтон Кэпиталз","Питтсбург Пингвинз","Детройт Ред Уингз","Чикаго Блэкхокс","Лос-Анджелес Кингз"};
    const std::vector<std::string> volleyballClubs = {"Зенит Санкт-Петербург","Локомотив Новосибирск","Динамо Москва","Белогорье","Факел Ямал","Кузбасс","Газпром-Югра","Динамо-ЛО","Урал Уфа","Нова","Трентино","Лубе Чивитанова","Модена","Ястшембский Венгель"};
    // У каждого дополнительного клуба свой выдуманный состав.
    const std::vector<std::string> firstNames = {"Александр","Максим","Даниил","Иван","Артём","Михаил","Егор","Кирилл","Никита","Роман","Матвей","Тимур","Илья","Глеб","Лев","Денис","Павел","Владислав","Антон","Ярослав","Степан","Фёдор","Олег"};
    const std::vector<std::string> lastNames = {"Соколов","Кузнецов","Попов","Лебедев","Новиков","Морозов","Волков","Зайцев","Павлов","Семёнов","Голубев","Виноградов","Беляев","Тарасов","Комаров","Орлов","Фомин","Михайлов","Козлов","Егоров","Баранов","Гусев","Титов"};
    auto addTeamWithRoster = [&](const std::string& sport, const std::string& club, int rosterSize) {
        manager.addTeam(sport, club, "10.12.2026");
        for (int i = 0; i < rosterSize; ++i) {
            const std::string player = firstNames[(i + static_cast<int>(club.size())) % firstNames.size()] + " " +
                lastNames[(i * 3 + static_cast<int>(club.size())) % lastNames.size()] + " (" + club + ")";
            manager.addAthlete(player, {sport});
            manager.addPlayerToTeam(player, sport, club);
        }
    };
    for (const auto& n : footballClubs) addTeamWithRoster("Football", n, 18);
    for (const auto& n : hockeyClubs) addTeamWithRoster("Hockey", n, 20);
    for (const auto& n : volleyballClubs) addTeamWithRoster("Volleyball", n, 14);

    // В индивидуальных дисциплинах создаём ровно 16 заявок-команд и
    // закрепляем за каждой отдельного спортсмена.
    auto ensureIndividualRosters = [&](const std::string& sport) {
        const std::vector<std::string> tennisTeams = {
            "Северный корт", "Академия форхенда", "Ракетный клуб Атлас", "Теннисная лига Нева",
            "Корт Золотой мяч", "Прайм Теннис", "Клуб Эйс", "Открытый корт",
            "Теннисная школа Мастер", "Гринсет Арена", "Клуб Большой игры", "Теннисный кампус",
            "Серебряная ракетка", "Корт Чемпионов", "Теннисный клуб Маяк", "Академия подачи"
        };
        const std::vector<std::string> swimmingTeams = {
            "АкваВектор", "Синяя дорожка", "Школа баттерфляя", "Бассейн Атлант",
            "Волна Арена", "Клуб Быстрый старт", "АкваПульс", "Лазурный бассейн",
            "Школа кроля", "Водный горизонт", "АкваЛига", "Дельта Свим",
            "Клуб Морская звезда", "Бассейн Олимп", "Спринт Аква", "Академия глубины"
        };
        const std::vector<std::string> tennisNames = {
            "Элина Зарецкая", "Тимофей Артамонов", "Милана Корнеева", "Герман Сафронов",
            "Варвара Белкина", "Дамир Алексеев", "Арина Мельникова", "Константин Рябов",
            "Лилия Гаврилова", "Родион Чернов", "Таисия Климова", "Мирон Фадеев",
            "Ника Сазонова", "Всеволод Крылов", "Яна Воронцова", "Платон Гусаров"
        };
        const std::vector<std::string> swimmingNames = {
            "Агата Нестерова", "Матвей Сафин", "Вера Лукина", "Арсений Демин",
            "Злата Котова", "Тихон Блинов", "Есения Фролова", "Марат Гаврилов",
            "Лада Елисеева", "Семён Трофимов", "Майя Куликова", "Данила Руднев",
            "Алиса Гришина", "Филипп Белов", "Кира Жданова", "Леонид Мартынов"
        };
        const auto& teamNames = sport == "Tennis" ? tennisTeams : swimmingTeams;
        const auto& athleteNames = sport == "Tennis" ? tennisNames : swimmingNames;

        for (const auto& teamName : teamNames) manager.addTeam(sport, teamName, "10.12.2026");
        const auto teams = manager.getTeams(sport);
        for (size_t i = 0; i < teamNames.size(); ++i) {
            bool assigned = false;
            for (const auto& athlete : manager.getAthletes()) {
                if (athlete->getTeam(sport) == teamNames[i]) { assigned = true; break; }
            }
            if (!assigned) {
                const std::string athleteName = athleteNames[i];
                manager.addAthlete(athleteName, {sport});
                manager.addPlayerToTeam(athleteName, sport, teamNames[i]);
            }
        }
    };
    ensureIndividualRosters("Tennis");
    ensureIndividualRosters("Swimming");

    setupUi();
    updateUI();
}

void MainWindow::setupUi() {
    tabs = new QTabWidget(this);
    setCentralWidget(tabs);

    // ================= ВКЛАДКА 1: КОМАНДЫ =================
    auto* teamsTab = new QWidget();
    auto* teamsLayout = new QVBoxLayout(teamsTab);
    
    auto* btnAddTeam = new QPushButton("Создать команду");
    connect(btnAddTeam, &QPushButton::clicked, this, [this]() {
        std::vector<std::shared_ptr<Athlete>> allAthletes = manager.getAthletes();
        DialogAddTeam dialog(allAthletes, this);
        if (dialog.exec() == QDialog::Accepted) {
            const auto sport = dialog.getSportType().toStdString();
            const auto selected = dialog.getPlayers();
            if (selected.size() < static_cast<int>(manager.getRequiredAthletes(sport))) {
                QMessageBox::warning(this, "Ошибка", "Недостаточно спортсменов для создания команды.");
                return;
            }
            for (const auto& team : manager.getTeams(sport)) {
                if (team->getName() == dialog.getTeamName().toStdString()) {
                    QMessageBox::warning(this, "Ошибка", "Команда с таким названием уже существует.");
                    return;
                }
            }
            manager.addTeam(sport, dialog.getTeamName().toStdString(), "");
            for (const auto& p : selected) manager.addPlayerToTeam(p.toStdString(), sport, dialog.getTeamName().toStdString());
            updateUI();
        }
    });
    teamsLayout->addWidget(btnAddTeam);
    auto* teamFilterRow = new QHBoxLayout();
    teamFilterRow->addWidget(new QLabel("Вид спорта:"));
    teamSportSelector = new QComboBox();
    teamSportSelector->addItem("Футбол", "Football");
    teamSportSelector->addItem("Хоккей", "Hockey");
    teamSportSelector->addItem("Волейбол", "Volleyball");
    teamSportSelector->addItem("Теннис", "Tennis");
    teamSportSelector->addItem("Плавание", "Swimming");
    teamFilterRow->addWidget(teamSportSelector);
    teamFilterRow->addStretch();
    teamsLayout->addLayout(teamFilterRow);
    connect(teamSportSelector, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this](int) { updateUI(); });

    teamsTable = new QTableWidget(0, 4);
    teamsTable->setHorizontalHeaderLabels({"Название", "Вид спорта", "Срок участия", "Очки"});
    teamsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    auto* teamDetails = new QTextBrowser(); teamDetails->setMinimumWidth(300);
    teamDetails->setSearchPaths({QCoreApplication::applicationDirPath() + "/assets"});
    teamDetails->setHtml("<h2>Профиль команды</h2><p>Выберите команду.</p>");
    auto* teamRow = new QHBoxLayout(); teamRow->addWidget(teamsTable,3); teamRow->addWidget(teamDetails,2); teamsLayout->addLayout(teamRow);
    connect(teamsTable,&QTableWidget::cellClicked,this,[this,teamDetails](int row,int){
        if(!teamsTable->item(row,0)) return; const QString name=teamsTable->item(row,0)->text();
        const QString sp=teamsTable->item(row,1)->text()=="Футбол"?"Football":teamsTable->item(row,1)->text()=="Хоккей"?"Hockey":teamsTable->item(row,1)->text()=="Волейбол"?"Volleyball":teamsTable->item(row,1)->text()=="Теннис"?"Tennis":"Swimming";
        for(const auto& t:manager.getTeams(sp.toStdString())) if(QString::fromStdString(t->getName())==name){
            QString imageName = sp == "Tennis" ? "tennis_profile.jpg" : sp == "Swimming" ? "swimming_profile.jpg" : "club_profile.jpg";
            if (sp == "Hockey") {
                static const QMap<QString, QString> hockeyLogos = {
                    {"Бостон Брюинз", "hockey_logos/boston-bruins-logo-footylogos-320.png"},
                    {"Монреаль Канадиенс", "hockey_logos/montreal-canadiens-logo-footylogos-320.png"},
                    {"Эдмонтон Ойлерз", "hockey_logos/edmonton-oilers-logo-footylogos-320.png"},
                    {"Колорадо Эвеланш", "hockey_logos/colorado-avalanche-logo-footylogos-320.png"},
                    {"Вегас Голден Найтс", "hockey_logos/vegas-golden-knights-logo-footylogos-320.png"},
                    {"Тампа-Бэй Лайтнинг", "hockey_logos/tampa-bay-lightning-logo-footylogos-320.png"},
                    {"Флорида Пантерз", "hockey_logos/florida-panthers-logo-footylogos-320.png"},
                    {"Даллас Старз", "hockey_logos/dallas-stars-logo-footylogos-320.png"},
                    {"Каролина Харрикейнз", "hockey_logos/carolina-hurricanes-logo-footylogos-320.png"},
                    {"Вашингтон Кэпиталз", "hockey_logos/washington-capitals-logo-footylogos-320.png"},
                    {"Питтсбург Пингвинз", "hockey_logos/pittsburgh-penguins-logo-footylogos-320.png"},
                    {"Детройт Ред Уингз", "hockey_logos/detroit-red-wings-logo-footylogos-320.png"},
                    {"Чикаго Блэкхокс", "hockey_logos/chicago-blackhawks-logo-footylogos-320.png"},
                    {"Лос-Анджелес Кингз", "hockey_logos/los-angeles-kings-logo-footylogos-320.png"},
                    {"Нью-Йорк Рейнджерс", "hockey_logos/new-york-rangers-logo-footylogos-320.png"},
                    {"Торонто Мейпл Лифс", "hockey_logos/toronto-maple-leafs-logo-footylogos-320.png"}
                };
                imageName = hockeyLogos.value(name, "club_profile.jpg");
            }
            QString rosterHtml;
            for (const auto& athlete : manager.getAthletes()) {
                if (athlete->getTeam(sp.toStdString()) == t->getName())
                    rosterHtml += "<li>" + QString::fromStdString(athlete->getName()).toHtmlEscaped() + "</li>";
            }
            if (rosterHtml.isEmpty()) rosterHtml = "<li>Состав пока не сформирован</li>";
            teamDetails->setHtml(QString("<div style='background:#1b304b;border:1px solid #3b6590;border-radius:14px;padding:14px'>"
                "<div align='center'><img src='%1' width='180' height='180'></div>"
                "<h2 style='color:#e5bd63'>%2</h2><p>%3</p><hr><h3>Состав команды</h3><ul>%4</ul>"
                "<hr><h3>Достижения</h3><p>Трофеи: <b>%5</b></p><p>Очки: %6</p><p>Победы: %7</p>"
                "<p style='color:#91a9c5'>Трофей начисляется только после полной победы в турнире.</p></div>")
                .arg(imageName).arg(name.toHtmlEscaped()).arg(teamsTable->item(row,1)->text().toHtmlEscaped()).arg(rosterHtml)
                .arg(t->getTrophies()).arg(t->getPoints()).arg(t->getWins())); break; }
    });
    tabs->addTab(teamsTab, "Команды");

    // ================= ВКЛАДКА 2: ИГРОКИ =================
    auto* playersTab = new QWidget();
    auto* playersLayout = new QVBoxLayout(playersTab);
    
    auto* btnAddPlayer = new QPushButton("Создать игрока");
    connect(btnAddPlayer, &QPushButton::clicked, this, [this]() {
        DialogAddPlayer dialog(this);
        if (dialog.exec() == QDialog::Accepted) {
            const auto fullName = dialog.getPlayerName().toStdString();
            bool duplicate = false;
            for (const auto& athlete : manager.getAthletes())
                if (athlete->getName() == fullName) duplicate = true;
            if (duplicate) {
                QMessageBox::warning(this, "Ошибка", "Спортсмен с таким именем уже существует.");
                return;
            }
            manager.addAthlete(fullName, dialog.getSports());
            updateUI();
        }
    });
    playersLayout->addWidget(btnAddPlayer);
    auto* playerFilterRow = new QHBoxLayout();
    playerFilterRow->addWidget(new QLabel("Вид спорта:"));
    playerSportSelector = new QComboBox();
    playerSportSelector->addItem("Футбол", "Football");
    playerSportSelector->addItem("Хоккей", "Hockey");
    playerSportSelector->addItem("Волейбол", "Volleyball");
    playerSportSelector->addItem("Теннис", "Tennis");
    playerSportSelector->addItem("Плавание", "Swimming");
    playerFilterRow->addWidget(playerSportSelector);
    playerFilterRow->addStretch();
    playersLayout->addLayout(playerFilterRow);
    connect(playerSportSelector, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this](int) { updateUI(); });

    playersTable = new QTableWidget(0, 3);
    playersTable->setHorizontalHeaderLabels({"Имя", "Виды спорта", "Команда"});
    playersTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    playersTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    playersTable->setSelectionMode(QAbstractItemView::SingleSelection);
    auto* playerDetails = new QTextBrowser(); playerDetails->setMinimumWidth(300); playerDetails->setHtml("<h2>Профиль спортсмена</h2><p>Выберите спортсмена.</p>");
    auto* playerRow = new QHBoxLayout(); playerRow->addWidget(playersTable,3); playerRow->addWidget(playerDetails,2); playersLayout->addLayout(playerRow);
    auto* transferButton = new QPushButton("Перевести выбранного игрока в другую команду", this);
    playersLayout->addWidget(transferButton);
    connect(transferButton, &QPushButton::clicked, this, [this]() {
        const int row = playersTable->currentRow();
        if (row < 0 || !playersTable->item(row, 0)) { QMessageBox::information(this, "Перевод", "Сначала выберите спортсмена в таблице."); return; }
        const std::string playerName = playersTable->item(row, 0)->text().toStdString();
        auto athletes = manager.getAthletes();
        auto it = std::find_if(athletes.begin(), athletes.end(), [&](const auto& a){ return a->getName() == playerName; });
        if (it == athletes.end()) return;
        QStringList sports; for (const auto& sp : (*it)->getSports()) sports << QString::fromStdString(sp);
        bool ok = false; QString sport = QInputDialog::getItem(this, "Вид спорта", "Выберите вид спорта для перехода:", sports, 0, false, &ok);
        if (!ok) return;
        if (manager.getState(sport.toStdString()) != TournamentState::PlayoffDone) {
            QMessageBox::warning(this, "Переход пока недоступен", "Перевод между командами разрешён после завершения турнира по выбранному виду спорта.");
            return;
        }
        auto teams = manager.getTeams(sport.toStdString()); QStringList names;
        for (const auto& team : teams) if (team->getName() != (*it)->getTeam(sport.toStdString())) names << QString::fromStdString(team->getName());
        if (names.isEmpty()) { QMessageBox::warning(this, "Нет команд", "Для выбранного вида спорта нет другой команды."); return; }
        QString target = QInputDialog::getItem(this, "Новая команда", "Выберите команду:", names, 0, false, &ok);
        if (!ok) return;
        if (!manager.transferAthlete(playerName, sport.toStdString(), target.toStdString(), QDate::currentDate().toString("dd.MM.yyyy").toStdString()))
            QMessageBox::warning(this, "Перевод не выполнен", "Не удалось выполнить переход.");
        updateUI();
    });
    connect(playersTable, &QTableWidget::cellDoubleClicked, this, [this, playerDetails](int row, int) {
        if (!playersTable->item(row, 0)) return;
        const std::string name = playersTable->item(row, 0)->text().toStdString();
        for (const auto& athlete : manager.getAthletes()) if (athlete->getName() == name) {
            QString details = "Спортсмен: " + QString::fromStdString(name) + "\n\nМатчи: " + QString::number(athlete->getMatchesPlayed()) + "\nПобеды: " + QString::number(athlete->getWins()) + "\nРейтинг: " + QString::number(athlete->getRating()) + "\n\nИстория переходов:\n";
            const auto& transfers = athlete->getTransfers();
            if (transfers.empty()) details += "Переходов пока не было.\n";
            for (const auto& tr : transfers) details += QString::fromStdString(tr.date + " | " + tr.sport + " | " + (tr.fromTeam.empty() ? "Без команды" : tr.fromTeam) + " → " + tr.toTeam) + "\n";
            details += "\nСтатистика по командам:\n";
            for (const auto& c : athlete->getCareer()) details += QString::fromStdString(c.sport + " — " + c.team) + ": матчи " + QString::number(c.matches) + ", победы " + QString::number(c.wins) + ", трофеи " + QString::number(c.trophies) + "\n";
            playerDetails->setHtml(QString("<div style='background:#1b304b;border:1px solid #3b6590;border-radius:14px;padding:18px'><div style='width:90px;height:90px;border-radius:45px;background:#285d91;color:white;font-size:30px;text-align:center;padding-top:25px'>%1</div><h2 style='color:#e5bd63'>%2</h2><p>%3</p><hr><p>Матчи: <b>%4</b></p><p>Победы: <b>%5</b></p><p>Рейтинг: <b>%6</b></p><p>Трофеи по карьере: <b>%7</b></p></div>").arg(QString::fromStdString(name).left(1)).arg(QString::fromStdString(name)).arg(playersTable->item(row,1)->text()).arg(athlete->getMatchesPlayed()).arg(athlete->getWins()).arg(athlete->getRating()).arg(athlete->getCareer().size()));
            break;
        }
    });
    tabs->addTab(playersTab, "Игроки");

    // ================= ВКЛАДКА 3: ТУРНИРЫ =================
    auto* tourTab = new QWidget();
    auto* tourLayout = new QVBoxLayout(tourTab);
    auto* top = new QHBoxLayout();
    
    sportSelector = new QComboBox();
    sportSelector->addItem("Футбол", "Football");
    sportSelector->addItem("Хоккей", "Hockey");
    sportSelector->addItem("Теннис", "Tennis");
    sportSelector->addItem("Волейбол", "Volleyball");
    sportSelector->addItem("Плавание", "Swimming");
    connect(sportSelector, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::updateUI);
    top->addWidget(new QLabel("Вид спорта:"));
    top->addWidget(sportSelector);

    auto* btnCreateTour = new QPushButton("Создать турнир");
    connect(btnCreateTour, &QPushButton::clicked, this, [this]() {
        std::map<std::string, int> teamCounts;
        for (const std::string& sp : {"Football", "Hockey", "Tennis", "Volleyball", "Swimming"})
            teamCounts[sp] = static_cast<int>(manager.getTeams(sp).size());
        DialogCreateTournament dialog(teamCounts, this);
        if (dialog.exec() == QDialog::Accepted) {
            bool success = manager.createTournament(
                dialog.getName().toStdString(), dialog.getDate().toStdString(),
                dialog.getSport().toStdString(), dialog.getNumTeams(), dialog.getFormat());
            if (success) updateUI();
        }
    });
    top->addWidget(btnCreateTour);

    btnSimGroups = new QPushButton("Жеребьевка");
    connect(btnSimGroups, &QPushButton::clicked, this, &MainWindow::onSimulateGroups);
    top->addWidget(btnSimGroups);

    btnPlayoff = new QPushButton("Плей-офф");
    connect(btnPlayoff, &QPushButton::clicked, this, &MainWindow::onStartPlayoff);
    top->addWidget(btnPlayoff);
    
    tourLayout->addLayout(top);

    tournamentTable = new QTableWidget(0, 5);
    tournamentTable->setHorizontalHeaderLabels({"Команда", "И", "В", "Н", "П"});
    tournamentTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tourLayout->addWidget(tournamentTable);

    logBox = new QTextEdit();
    logBox->setReadOnly(true);
    tourLayout->addWidget(logBox);
    tabs->addTab(tourTab, "Турниры");

    auto* ratingTab = new QWidget();
    auto* ratingLayout = new QVBoxLayout(ratingTab);
    ratingLayout->addWidget(new QLabel("Рейтинг команд-победителей по всем видам спорта"));
    winnersTable = new QTableWidget(0, 3);
    winnersTable->setHorizontalHeaderLabels({"Команда", "Вид спорта", "Трофеи"});
    winnersTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ratingLayout->addWidget(winnersTable);
    ratingLayout->addWidget(new QLabel("ТОП-20 спортсменов по рейтингу и индивидуальные результаты"));
    athleteRatingTable = new QTableWidget(0, 6);
    athleteRatingTable->setHorizontalHeaderLabels({"Спортсмен", "Вид спорта", "Команда", "Матчи", "Победы", "Рейтинг"});
    athleteRatingTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ratingLayout->addWidget(athleteRatingTable);
    tabs->addTab(ratingTab, "Рейтинг и результаты");

    resize(1100, 800);
}

void MainWindow::updateUI() {
    auto sportRu = [](const std::string& s) -> QString {
        if (s == "Football") return "Футбол";
        if (s == "Hockey") return "Хоккей";
        if (s == "Tennis") return "Теннис";
        if (s == "Volleyball") return "Волейбол";
        if (s == "Swimming") return "Плавание";
        return QString::fromStdString(s);
    };
    QString sport = sportSelector->currentData().toString();
    if (sport.isEmpty()) return;

    auto state = manager.getState(sport.toStdString());
    const bool tournamentCreated = manager.hasTournament(sport.toStdString());
    const QString format = QString::fromStdString(manager.getTournamentFormat());
    const bool directPlayoff = format == "Плей-офф";
    btnSimGroups->setText(directPlayoff ? "Жеребьёвка" : "Начать турнир");
    btnSimGroups->setEnabled(tournamentCreated && state == TournamentState::None);
    btnPlayoff->setEnabled(tournamentCreated && state == TournamentState::GroupStageDone
                           && (directPlayoff || format == "Смешанная"));


    const QString teamsSport = teamSportSelector ? teamSportSelector->currentData().toString() : sport;
    teamsTable->setRowCount(0);
    for (auto& t : manager.getTeams(teamsSport.toStdString())) {
        int row = teamsTable->rowCount(); teamsTable->insertRow(row);
        teamsTable->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(t->getName())));
        teamsTable->setItem(row, 1, new QTableWidgetItem(sportRu(t->getSport())));
        teamsTable->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(t->getTransferDate())));
        teamsTable->setItem(row, 3, new QTableWidgetItem(QString::number(t->getPoints())));
    }

    const QString playersSport = playerSportSelector ? playerSportSelector->currentData().toString() : sport;
    playersTable->setRowCount(0);
    auto athletes = manager.getAthletes();
    std::sort(athletes.begin(), athletes.end(), [](auto a, auto b) { return a->getRating() > b->getRating(); });
    for (auto& a : athletes) {
        const auto athleteSportList = a->getSports();
        if (std::find(athleteSportList.begin(), athleteSportList.end(), playersSport.toStdString()) == athleteSportList.end()) continue;
        int row = playersTable->rowCount(); playersTable->insertRow(row);
        QStringList sportsList;
        for (const auto& s : a->getSports()) sportsList << sportRu(s);
        playersTable->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(a->getName())));
        playersTable->setItem(row, 1, new QTableWidgetItem(sportsList.join(", ")));
        playersTable->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(a->getTeam(playersSport.toStdString()))));
    }

    tournamentTable->setRowCount(0);
    for (auto& t : manager.getTeams(sport.toStdString())) {
        int row = tournamentTable->rowCount(); tournamentTable->insertRow(row);
        tournamentTable->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(t->getName())));
        tournamentTable->setItem(row, 1, new QTableWidgetItem(QString::number(t->getMatches())));
        tournamentTable->setItem(row, 2, new QTableWidgetItem(QString::number(t->getWins())));
        tournamentTable->setItem(row, 3, new QTableWidgetItem(QString::number(t->getDraws())));
        tournamentTable->setItem(row, 4, new QTableWidgetItem(QString::number(t->getLosses())));
    }
    winnersTable->setRowCount(0);
    std::vector<std::shared_ptr<Team>> allTeams;
    for (const std::string& sp : {"Football", "Hockey", "Tennis", "Volleyball", "Swimming"}) {
        auto group = manager.getTeams(sp);
        allTeams.insert(allTeams.end(), group.begin(), group.end());
    }
    std::sort(allTeams.begin(), allTeams.end(), [](const auto& a, const auto& b) {
        return a->getTrophies() > b->getTrophies();
    });
    for (const auto& team : allTeams) {
        int row = winnersTable->rowCount(); winnersTable->insertRow(row);
        winnersTable->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(team->getName())));
        winnersTable->setItem(row, 1, new QTableWidgetItem(sportRu(team->getSport())));
        winnersTable->setItem(row, 2, new QTableWidgetItem(QString::number(team->getTrophies())));
    }
    athleteRatingTable->setRowCount(0);
    auto ratedAthletes = manager.getAthletes();
    std::sort(ratedAthletes.begin(), ratedAthletes.end(), [](const auto& a, const auto& b) {
        return a->getRating() > b->getRating();
    });
    if (ratedAthletes.size() > 20) ratedAthletes.resize(20);
    for (const auto& athlete : ratedAthletes) {
        QStringList athleteSports;
        for (const auto& sp : athlete->getSports()) athleteSports << sportRu(sp);
        int row = athleteRatingTable->rowCount(); athleteRatingTable->insertRow(row);
        athleteRatingTable->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(athlete->getName())));
        athleteRatingTable->setItem(row, 1, new QTableWidgetItem(athleteSports.join(", ")));
        athleteRatingTable->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(athlete->getTeam())));
        athleteRatingTable->setItem(row, 3, new QTableWidgetItem(QString::number(athlete->getMatchesPlayed())));
        athleteRatingTable->setItem(row, 4, new QTableWidgetItem(QString::number(athlete->getWins())));
        athleteRatingTable->setItem(row, 5, new QTableWidgetItem(QString::number(athlete->getRating())));
    }

    for (auto* table : {teamsTable, playersTable, tournamentTable, winnersTable, athleteRatingTable}) {
        // Столбцы сохраняют стандартную ширину, пока таблица пуста,
        // и увеличиваются по содержимому после добавления записей.
        table->horizontalHeader()->setStretchLastSection(false);
        table->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
        table->resizeColumnsToContents();
        table->resizeRowsToContents();
    }
}

void MainWindow::onSimulateGroups() {
    QString sport = sportSelector->currentData().toString();
    
    if (manager.getTournamentFormat() == "Плей-офф") {
        auto teams = manager.getTeams(sport.toStdString());
        const int selectedCount = manager.getTournamentTeamCount(sport.toStdString());
        if (selectedCount > 0 && teams.size() > static_cast<size_t>(selectedCount))
            teams.resize(static_cast<size_t>(selectedCount));
        if (teams.size() < 2) {
            QMessageBox::warning(this, "Ошибка", "Для плей-офф нужно минимум 2 команды!");
            return;
        }
        DialogDrawPlayoff dialog(teams, this);
        if (dialog.exec() == QDialog::Accepted) {
            auto matches = dialog.getMatches();
            manager.manualDrawPlayoff(sport.toStdString(), matches);
            logBox->setText(QString::fromStdString(manager.getResultsLog(sport.toStdString())));
            updateUI();
        }
    } else {
        manager.simulateGroupStage(sport.toStdString());
        logBox->setText(QString::fromStdString(manager.getResultsLog(sport.toStdString())));
        updateUI();
    }
}

void MainWindow::onStartPlayoff() {
    QString sport = sportSelector->currentData().toString();
    manager.startPlayoff(sport.toStdString());

    const auto rounds = manager.getPlayoffRoundsDisplay(sport.toStdString());
    if (rounds.empty()) {
        QMessageBox::information(this, "Плей-офф", "Для выбранного турнира нет доступной сетки плей-офф.");
        updateUI();
        return;
    }
    PlayoffMatchDisplay thirdPlace;
    const bool hasThirdPlace = manager.getThirdPlaceDisplay(sport.toStdString(), thirdPlace);

    QDialog bracketDialog(this);
    bracketDialog.setWindowTitle("Сетка плей-офф — " + sportSelector->currentText());
    bracketDialog.setWindowState(bracketDialog.windowState() | Qt::WindowFullScreen);
    auto* layout = new QVBoxLayout(&bracketDialog);
    auto* bracket = new PlayoffBracketView(rounds, hasThirdPlace, thirdPlace);
    layout->addWidget(bracket, 1);
    auto* closeButton = new QPushButton("Закрыть", &bracketDialog);
    closeButton->setFixedWidth(120);
    connect(closeButton, &QPushButton::clicked, &bracketDialog, &QDialog::accept);
    auto* closeRow = new QHBoxLayout();
    closeRow->addStretch();
    closeRow->addWidget(closeButton);
    closeRow->addStretch();
    layout->addLayout(closeRow);
    bracketDialog.exec();
    updateUI();
}
