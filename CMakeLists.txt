cmake_minimum_required(VERSION 3.16)
project(SportsClub LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_add_executable(SportsClub
    main.cpp
    include/Athlete.h
    include/ClubManager.h
    include/Coach.h
    include/DialogAddPlayer.h
    include/DialogAddTeam.h
    include/DialogCreateTournament.h
    include/DialogDrawPlayoff.h
    include/Equipment.h
    include/MainWindow.h
    include/Match.h
    include/OperationLog.h
    include/PlayoffBracket.h
    include/Standings.h
    include/Subscription.h
    include/Team.h
    include/Tournament.h
    include/TournamentManager.h
    include/Training.h
    include/Visitor.h
    src/Athlete.cpp
    src/ClubManager.cpp
    src/Coach.cpp
    src/DialogAddPlayer.cpp
    src/DialogAddTeam.cpp
    src/DialogCreateTournament.cpp
    src/DialogDrawPlayoff.cpp
    src/Equipment.cpp
    src/MainWindow.cpp
    src/Match.cpp
    src/OperationLog.cpp
    src/PlayoffBracket.cpp
    src/Standings.cpp
    src/Team.cpp
    src/Tournament.cpp
    src/TournamentManager.cpp
    src/Training.cpp
)
target_include_directories(SportsClub PRIVATE include)
target_link_libraries(SportsClub PRIVATE Qt6::Widgets)

# AUTOMOC обрабатывает Q_OBJECT в заголовках Qt-классов.

# Картинки профилей команд копируются рядом с исполняемым файлом.
file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/assets DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
