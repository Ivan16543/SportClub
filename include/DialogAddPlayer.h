#pragma once
#include <QDialog>
#include <QLineEdit>
#include <QListWidget>
#include <vector>
#include <string>

class DialogAddPlayer : public QDialog {
public:
    explicit DialogAddPlayer(QWidget* parent = nullptr);
    QString getPlayerName() const;
    std::vector<std::string> getSports() const;
private:
    QLineEdit* firstNameInput;
    QLineEdit* lastNameInput;
    QListWidget* sportInput;
};
