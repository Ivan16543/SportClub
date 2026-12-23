#pragma once
#include <QDialog>
#include <QLineEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QLabel>
#include <map>
#include <string>

class DialogCreateTournament : public QDialog {
    Q_OBJECT
public:
    explicit DialogCreateTournament(const std::map<std::string, int>& teamCounts, QWidget* parent = nullptr);
    QString getName() const;
    QString getDate() const;
    QString getSport() const;
    int getNumTeams() const;
    int getFormat() const;
private:
    QLineEdit* nameInput;
    QLineEdit* dateInput;
    QComboBox* sportInput;
    QSpinBox* numTeamsInput;
    QComboBox* formatInput;
    QLabel* availabilityLabel;
    std::map<std::string, int> teamCounts;
};