#include "header/GameEngine.h"
#include "header/HelperMethods.h"
#include <format>

int main()
{
	/*
	 * Start A new Game
	 * Instantiate a new GameEngine
	 */

	GameEngine* game = GameEngine::getInstance();

	int pos = 0;
	ErrorType inputStatus;

	/* Game Super Loop */
	for (;;)
	{
		game->startRound();
		/* Round Super Loop */
		for (;;)
		{
			do
			{
				std::cout << std::format("{}'s input: ", game->getCurrentPlayer()->getName());
				pos = readInt();
				inputStatus = game->playerInput(game->getCurrentPlayer(), pos);
				switch (inputStatus)
				{
				case ErrorType::NoErr:
					game->setMap(game->getCurrentPlayer(), pos);
					break;
				case ErrorType::invalid:
					std::cout << "This position is already occupied" << std::endl;
					break;
				case ErrorType::out_of_bound:
					std::cout << "Input is outside" << std::endl;
					break;
				}
			} while (inputStatus != ErrorType::NoErr);

			std::cout << "***********************************" << std::endl;
			game->printMap();
			std::cout << "***********************************" << std::endl;
			game->switchCurrentPlayer();

			if (game->checkWinner() == RoundStatus::Win)
			{
				game->terminateRound(game->getWinner());
				std::cout << "***********************************" << std::endl;
				break;
			}
			else if (game->checkWinner() == RoundStatus::Draw)
			{
				game->terminateRound();
				std::cout << "***********************************" << std::endl;
				break;
			}
			else
			{
				// game->checkWinner() returns Pass
				// Keep the round going
			}
		}
		game->showPlayerScores();
		std::cout << "***********************************" << std::endl;
		if (game->maxScoreReached())
		{
			game->terminateGame();
			break;
		}
		else
			continue;
	}

	char terminate{ '_' };
	std::cout << "Thank You for Playing !\nPress any key to terminate...";
	std::cin >> terminate;

	return 0;
}