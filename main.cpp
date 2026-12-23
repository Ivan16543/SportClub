#include <QApplication>
#include <QFont>
#include "MainWindow.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    QFont font("Segoe UI", 10);
    app.setFont(font);

    QString styleSheet = R"(
        QWidget { color: #eaf2ff; font-family: "Segoe UI", sans-serif; font-size: 10pt; }
        QMainWindow, QDialog { background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #061329, stop:0.55 #0a2145, stop:1 #07172f); }
        QWidget#centralWidget { background: transparent; }
        QTabWidget::pane { background: #0b1d39; border: 1px solid #1e4778; border-radius: 12px; top: -1px; }
        QTabBar { background: transparent; }
        QTabBar::tab { background: #102747; color: #a9bddb; padding: 11px 20px; border: 1px solid #1b3d68; border-bottom: none; border-top-left-radius: 9px; border-top-right-radius: 9px; margin-right: 5px; min-width: 90px; }
        QTabBar::tab:selected { background: #164b87; color: #ffffff; font-weight: bold; border-color: #3a91e8; }
        QTabBar::tab:hover:!selected { background: #17365e; color: #eaf2ff; }
        QPushButton { background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #1678d5, stop:1 #1451a0); color: #ffffff; border: 1px solid #368fe8; padding: 9px 17px; border-radius: 8px; font-weight: bold; min-height: 18px; }
        QPushButton:hover { background: #2389ed; border-color: #78bdff; }
        QPushButton:pressed { background: #103f7c; }
        QPushButton:disabled { background: #26364e; color: #667b99; border: 1px solid #344761; }
        QLineEdit, QDateEdit, QSpinBox, QDoubleSpinBox { background: #0a1930; color: #eaf2ff; border: 1px solid #28517e; border-radius: 7px; padding: 8px; selection-background-color: #1d75c9; }
        QLineEdit:focus, QDateEdit:focus, QSpinBox:focus, QDoubleSpinBox:focus { border: 1px solid #55aaff; }
        QComboBox { background: #102747; color: #eaf2ff; border: 1px solid #28517e; border-radius: 7px; padding: 8px 10px; min-height: 20px; }
        QComboBox:hover { border-color: #55aaff; }
        QComboBox::drop-down { subcontrol-origin: padding; subcontrol-position: top right; width: 26px; border-left: 1px solid #28517e; border-top-right-radius: 7px; border-bottom-right-radius: 7px; }
        QComboBox::down-arrow { image: none; border-left: 5px solid transparent; border-right: 5px solid transparent; border-top: 6px solid #b9d8ff; width: 0; height: 0; margin-right: 6px; }
        QComboBox QAbstractItemView { background: #102747; color: #eaf2ff; border: 1px solid #28517e; selection-background-color: #1c5fa5; padding: 5px; }
        QTableWidget { background: #08172d; alternate-background-color: #0d2240; color: #e5efff; border: 1px solid #1d416d; gridline-color: #19385e; border-radius: 9px; padding: 5px; selection-background-color: #174f87; selection-color: white; }
        QTableWidget::item { padding: 8px; border-bottom: 1px solid #142f50; }
        QHeaderView::section { background: #12345b; color: #cfe4ff; padding: 10px 8px; border: none; border-right: 1px solid #1c4774; border-bottom: 2px solid #2e8de0; font-weight: bold; }
        QTextEdit, QTextBrowser { background: #08172d; color: #dceaff; border: 1px solid #1d416d; border-radius: 9px; padding: 9px; selection-background-color: #1d75c9; }
        QLabel { color: #dceaff; }
        QGroupBox { border: 1px solid #244a75; border-radius: 10px; margin-top: 12px; padding: 12px; color: #9dcaff; font-weight: bold; }
        QGroupBox::title { subcontrol-origin: margin; left: 12px; padding: 0 6px; }
        QScrollBar:vertical { border: none; background: #07162c; width: 10px; margin: 0; }
        QScrollBar::handle:vertical { background: #245487; min-height: 24px; border-radius: 5px; }
        QScrollBar::handle:vertical:hover { background: #398bd6; }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { border: none; background: none; }
        QScrollBar:horizontal { border: none; background: #07162c; height: 10px; margin: 0; }
        QScrollBar::handle:horizontal { background: #245487; min-width: 24px; border-radius: 5px; }
        QToolTip { background: #102747; color: #ffffff; border: 1px solid #398bd6; padding: 5px; }
    )";
    app.setStyleSheet(styleSheet);

    MainWindow w;
    w.show();
    return app.exec();
}