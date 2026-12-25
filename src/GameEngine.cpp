#include "GameEngine.h"

GameEngine *GameEngine::gameEngine_Ptr = nullptr;
int GameEngine::round = 1;

GameEngine::GameEngine() : winner{NULL}
{

    int gameMode = 0;
    std::cout << "\t\t\tT I C -- T A C -- T O E -- G A M E\t\t\t" << std::endl;
    std::cout << "\t\t\t**********************************" << std::endl;

    std::string player1Name = "Player 1";
    std::string player2Name = "Player 2";
    int randVal = 0;
    srand(time(0));
    randVal = (rand() % (2 - 1 + 1)) + 1;
    std::cout << "Enter Player 1 Name: ";
    std::cin >> player1Name;
    std::cout << "Enter Player 2 Name: ";
    std::cin >> player2Name;
    switch (randVal)
    {
    case 1:
        playerList[0] = Player(player1Name, 'X');
        playerList[1] = Player(player2Name, 'O');
        break;
    case 2:
        playerList[0] = Player(player1Name, 'O');
        playerList[1] = Player(player2Name, 'X');
        break;
    }
    mode = GameMode::MP;
    std::cout << "***********************************" << std::endl;

    while (maxScore == 0 || maxScore > 10)
    {
        std::cout << "Set Maximum Score: ";
        std::cin >> maxScore;
        std::cout << "Invalid Max score. Enter Score between 1 and 10" << std::endl;
    }

    std::cout << "***********************************" << std::endl;

    std::cout << playerList[0] << "\n"
              << "------------------\n"
              << playerList[1] << std::endl;
    std::cout << "***********************************" << std::endl;
    std::cout << "     |     |     \n"
              << "  " << "1" << "  |  " << "2" << "  |  " << "3" << " \n"
              << "_____|_____|_____\n"
              << "     |     |     \n"
              << "  " << "4" << "  |  " << "5" << "  |  " << "6" << " \n"
              << "_____|_____|_____\n"
              << "     |     |     \n"
              << "  " << "7" << "  |  " << "8" << "  |  " << "9" << " \n"
              << "     |     |     " << std::endl;

    std::cout << "***********************************" << std::endl;
    if (playerList[0].getSymbol() == 'X')
        currPlayer = playerList;
    else
        currPlayer = playerList + 1;

    map = Map();
}

void GameEngine::StartNewGame()
{
    int gameMode = 0;
    std::cout << "\t\t\tT I C -- T A C -- T O E -- G A M E\t\t\t" << std::endl;
    std::cout << "\t\t\t**********************************" << std::endl;
    std::cout << "Main Menu:" << std::endl;

    std::cout << "1 - Multiplayer Local" << std::endl;

    while (gameMode != 1)
        std::cin >> gameMode;
}
void GameEngine::printMap() const
{
    std::cout << map << std::endl;
}

void GameEngine::showPlayerScores() const
{
    std::cout << playerList[0] << std::endl;
    std::cout << "***********************************" << std::endl;
    std::cout << playerList[1] << std::endl;
}

void GameEngine::startRound()
{
    std::cout << "Round " << round << ":" << std::endl;
    std::cout << currPlayer->getName() << " starts" << std::endl;
    std::cout << "***********************************" << std::endl;
    printMap();
    std::cout << "***********************************" << std::endl;
}

ErrorType GameEngine::playerInput(Player *currPlayer, int pos)
{
    if (pos >= 1 || pos <= 9)
    {
        if (map.getPos(pos) == ' ')
            return ErrorType::NoErr;
        else
            return ErrorType::invalid;
    }
    else
        return ErrorType::out_of_bound;
}

void GameEngine::terminateRound(Player *winner)
{
    if (winner != NULL)
    {
        winner->incrementScore();
        std::cout << winner->getName() << " Won this round!" << std::endl;
    }
    else
    {
        std::cout << "This Round is a draw!" << std::endl;
    }

    ++round;

    playerList[0].toggleSymbol();
    playerList[1].toggleSymbol();

    if (playerList[0].getSymbol() == 'X')
        currPlayer = playerList;
    else
        currPlayer = playerList + 1;

    map.resetMap();
}

RoundStatus GameEngine::checkWinner()
{
    if (map.checkColumnComplete('O') || map.checkRowsComplete('O') || map.checkDiagonalComplete('O'))
    {
        if (playerList[0].getSymbol() == 'O')
            winner = &(playerList[0]);
        else
            winner = &(playerList[1]);

        return RoundStatus::Win;
    }
    else if (map.checkColumnComplete('X') || map.checkRowsComplete('X') || map.checkDiagonalComplete('X'))
    {
        if (playerList[0].getSymbol() == 'X')
            winner = &(playerList[0]);
        else
            winner = &(playerList[1]);

        return RoundStatus::Win;
    }
    else if (!map.checkEmptyCell())
        return RoundStatus::Draw;
    else
        return RoundStatus::Pass;
}

bool GameEngine::maxScoreReached()
{
    if (playerList[0].getScore() >= maxScore ||
        playerList[1].getScore() >= maxScore)
    {
        return true;
    }
    else
        return false;
}

void GameEngine::terminateGame()
{
    if (playerList[0].getScore() > playerList[1].getScore())
    {
        std::cout << "!!!" << playerList[0].getName() << " is WINNER !!!" << std::endl;
    }
    else
        std::cout << "!!! " << playerList[1].getName() << " is WINNER !!!" << std::endl;
}

Player *GameEngine::getCurrentPlayer() const
{
    return this->currPlayer;
}

void GameEngine::switchCurrentPlayer()
{
    if (*currPlayer == playerList[0])
        currPlayer = playerList + 1;
    else
        currPlayer = playerList;
}

Player *GameEngine::getWinner()
{
    return this->winner;
}

void GameEngine::setWinner(Player winner)
{
    this->winner = &winner;
}

void GameEngine::resetWinner()
{
    this->winner = NULL;
}

void GameEngine::setMap(const Player *curr, const int pos)
{
    map.updateMap(pos, curr->getSymbol());
}

GameEngine *GameEngine::getInstance()
{
    if (gameEngine_Ptr == NULL)
    {
        gameEngine_Ptr = new GameEngine();
        return gameEngine_Ptr;
    }
    else
        return gameEngine_Ptr;
}

GameEngine::~GameEngine()
{
    delete gameEngine_Ptr;
    gameEngine_Ptr = NULL;
}