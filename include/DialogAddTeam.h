#pragma once
#include <QDialog>
#include <QLabel>
#include <QLineEdit>
#include <QComboBox>
#include <QListWidget>
#include <QStringList>
#include <vector>
#include <memory>
#include <functional>
#include "Athlete.h"

class DialogAddTeam : public QDialog {
public:
    using QuickCreateCallback = std::function<void(const std::string&, const std::string&)>;
    explicit DialogAddTeam(const std::vector<std::shared_ptr<Athlete>>& availablePlayers,
                           QWidget* parent = nullptr,
                           QuickCreateCallback quickCreate = {});
    QString getTeamName() const;
    QString getSportType() const;
    QString getTransferDate() const { return {}; }
    QStringList getPlayers() const;
private:
    int requiredPlayers() const;
    int maxPlayers() const;
    void refreshPlayers();
    std::vector<std::shared_ptr<Athlete>> available;
    QuickCreateCallback quickCreateCallback;
    QLineEdit* nameInput;
    QComboBox* sportInput;
    QListWidget* playersList;
    QLabel* rosterHint;
};
