#include "level.h"
#include <assert.h>
#include <cmath>
#include <ctime>
#include <algorithm>


PathNode* Level::getTile(Vector2 pos)
{
	int tileX = (pos.x / NodeSize);
	int tileY = (pos.y / NodeSize) ;
	
	if (tileX < 0 || tileX >= NodeRow || tileY < 0 || tileY >= NodeColumn)
	{
		return nullptr;
	}
	else
	{
		return &tiles[tileX][tileY];
	}
}

void Level::AStarAlgorithm(PathNode* start, PathNode* target)
{	
	start->gCost = 0.0f;
	start->hCost = returnH(start, target);
	start->fCost = start->gCost + start->hCost;
	start->parent = nullptr;
	PathNode* current = nullptr;
	openList.push_back(start);

	while (!openList.empty())
	{	
		std::sort(openList.begin(), openList.end(), [](PathNode* a, PathNode* b) { return a->fCost < b->fCost; });
		current = openList.front();

		openList.erase(openList.begin());
		current->visited = true;

		if (current == target)
		{
			break;
		}

		for (auto nodeNeighbour : current->neighborsVec)
		{
			if (nodeNeighbour->blocked == true || nodeNeighbour->visited == true)
			{
				continue;
			}
		 	
			float cheaperFcost = current->gCost + returnH(current, nodeNeighbour);
			
			if (std::find(openList.begin(), openList.end(), nodeNeighbour) == openList.end())
			{
				if (cheaperFcost < nodeNeighbour->gCost)
				{
					nodeNeighbour->gCost = cheaperFcost;
					nodeNeighbour->hCost = returnH(nodeNeighbour, target);
					nodeNeighbour->fCost = nodeNeighbour->gCost + nodeNeighbour->hCost;
					nodeNeighbour->parent = current;
				}
				openList.push_back(nodeNeighbour);
			}
		}
	}
}

void Level::FindPath(PathNode* start, PathNode* target)
{
	PathNode* t = target;
	foundPath.push_back(t->position);

	while (t->parent != nullptr)
	{
		t = t->parent;
		foundPath.push_back(t->position);
	}
}

float Level::returnH(PathNode* current, PathNode* target)
{
	float hValue = sqrt((target->position.x - current->position.x)* (target->position.x - current->position.x) +
		(target->position.y - current->position.y) * (target->position.y - current->position.y));
	
		return hValue;
}

void Level::reset()
{
	for (int x = 0; x < NodeRow; x++)
	{
		for (int y = 0; y < NodeColumn; y++)
		{
			tiles[x][y].blocked = rand() % 2;
			tiles[x][y].visited = false;
			tiles[x][y].parent = nullptr;
			tiles[x][y].id = y * NodeColumn + x;
			tiles[x][y].fCost = INFINITY;
			tiles[x][y].gCost = INFINITY;
			tiles[x][y].hCost = INFINITY;
			tiles[x][y].position = { (float)x * (NodeSize + 1),(float)y * (NodeSize + 1) };
		}
	}
	for (int x = 0; x < NodeRow; x++)
	{
		for (int y = 0; y < NodeColumn; y++)
		{
			if (x > 0)
			{
				tiles[x][y].neighborsVec.push_back(&tiles[x - 1][y]);
			}
			if (x < NodeRow - 1)
			{
				tiles[x][y].neighborsVec.push_back(&tiles[x + 1][y]);
			}
			if (y > 0)
			{
				tiles[x][y].neighborsVec.push_back(&tiles[x][y - 1]);
			}
			if (y < NodeColumn - 1)
			{
				tiles[x][y].neighborsVec.push_back(&tiles[x][y + 1]);
			}

			//diagonally:
			if (y > 0 && x > 0)
			{
				tiles[x][y].neighborsVec.push_back(&tiles[x - 1][y - 1]);
			}
			if (y < NodeColumn - 1 && x > 0)
			{
				tiles[x][y].neighborsVec.push_back(&tiles[x - 1][y + 1]);
			}
			if (y > 0 && x < NodeRow - 1)
			{
				tiles[x][y].neighborsVec.push_back(&tiles[x + 1][y -1]);
			}
			if (y < NodeColumn - 1 && x < NodeRow - 1)
			{
				tiles[x][y].neighborsVec.push_back(&tiles[x + 1][y + 1]);
			}
		}
	}

	resetEntityPosition();
	Character.position =startNode->position;
	currentTargetNode = starTargetNode;
	AStarAlgorithm(startNode, currentTargetNode);

	FindPath(startNode, currentTargetNode);
	lastIndex= foundPath.size() - 1;
	waitTime = 0;
	successfullySoldStar = false;
}

void Level::resetEntityPosition()
{
	srand(time(0));

	int randRow = rand() % NodeRow;
	int randColumn = rand() % NodeColumn;
	int randStarRow = rand() % NodeRow;
	int randStarColumn = rand() % NodeColumn;
	int randShipRow = rand() % NodeRow;
	int randShipColumn = rand() % NodeColumn;
	int randTradeRow = rand() % NodeRow;
	int randTradeColumn = rand() % NodeColumn;

	indexR = randRow;
	indexC = randColumn;	
	starIndexR = randStarRow;
	starIndexC = randStarColumn;
	shipIndexR = randShipRow;
	shipIndexC = randShipColumn;
	tradeIndexR = randTradeRow;
	tradeIndexC = randTradeColumn;

	startNode = &tiles[indexR][indexC];
	starTargetNode = &tiles[starIndexR][starIndexC];
	spaceshipNode = &tiles[shipIndexR][shipIndexC];
	tradingNode = &tiles[tradeIndexR][tradeIndexC];
	
	//uncomment this if you'd like for the starChaser to be able to randomize starting position:
	/*Character.position = startNode->position;
	Character.shouldReset = startNode->blocked;*/
	Star.position = starTargetNode->position;
	Star.shouldReset = starTargetNode->blocked;
	Spaceship.position = spaceshipNode->position;
	Spaceship.shouldReset = spaceshipNode->blocked;
	TradingPost.position = tradingNode->position;
	TradingPost.shouldReset = tradingNode->blocked;
}

void Level::update()
{	
	srand(time(0));
	waitTime++;
	Vector2 mousePos = GetMousePosition();
	int hoveredTileX = (int)mousePos.x / NodeSize;
	int hoveredTileY = (int)mousePos.y / NodeSize;
	if (hoveredTileX >= 0 && hoveredTileY >= 0 && hoveredTileX < NodeRow && hoveredTileY < NodeColumn)
	{
		if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
		{
			tiles[hoveredTileX][hoveredTileY].blocked = true;
			changedMapLayout = true;
		}

		if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT))
		{
			tiles[hoveredTileX][hoveredTileY].blocked = false;
			changedMapLayout = true;
		}
	}
	for (int x = 0; x < NodeRow; x++)
	{
		for (int y = 0; y < NodeColumn; y++)
		{
			if (IsKeyPressed(KEY_C))
			{
				tiles[x][y].blocked = false;
				changedMapLayout = true;
			}
			if (IsKeyPressed(KEY_V))
			{
				tiles[x][y].blocked = rand() % 2;
				changedMapLayout = true;
			}
		}
	}

	if (Star.shouldReset == true || Spaceship.shouldReset == true || TradingPost.shouldReset == true)
	{
		resetEntityPosition();
	}	
	
	if (currentTargetNode->parent == nullptr)
	{
		ResetAllNodesForNewPath();
	}

	switch (Character.state)
	{
	case EntityState::MOVING_TO_STAR:
		MoveCharacter();
			break;

	case EntityState::MOVING_TO_TRADE:
		MoveCharacter();
		Star.position.x = Character.position.x;
		Star.position.y = Character.position.y;
		break;					

	case EntityState::IDLE:
		break;

	case EntityState::TIRED:
		MoveCharacter();
		if (Character.position.x == spaceshipNode->position.x && Character.position.y == spaceshipNode->position.y)
		{
			Character.energy += 4;
		}
		break;
	}

	if (successfullySoldStar == false)
	{
		if (changedMapLayout == true)
		{
			currentTargetNode = getTile(Star.position);
			Star.shouldReset = getTile(Star.position)->blocked;
			Spaceship.shouldReset = tiles[shipIndexR][shipIndexC].blocked;
			TradingPost.shouldReset = tiles[tradeIndexR][tradeIndexC].blocked;

			ResetAllNodesForNewPath();
			foundPath.clear();
			openList.clear();
			
			AStarAlgorithm(getTile(Character.position), currentTargetNode);
			FindPath(getTile(Character.position), currentTargetNode);
			changedMapLayout = false;
		}

		//when tired, starChaser goes to spaceShip
		//we make sure currentTargetNode is not already spaceship, so that the character does not get stuck there.
		if (Character.energy <= 1 && currentTargetNode != spaceshipNode)
		{
			currentTargetNode = spaceshipNode;
			ResetAllNodesForNewPath();
			Character.state = EntityState::TIRED;
		}

		if (ArrivedOnTargetPos(Character, spaceshipNode) == true)
		{
			currentTargetNode = getTile(Star.position);
			ResetAllNodesForNewPath();
			Character.state = EntityState::MOVING_TO_STAR;
		}
		if (ArrivedOnTargetPos(Character, getTile(Star.position)) == true && successfullySoldStar == false)
		{
			currentTargetNode = tradingNode;
			ResetAllNodesForNewPath();
			Character.state = EntityState::MOVING_TO_TRADE;
		}
		if (Star.position.x == TradingPost.position.x && Star.position.y == TradingPost.position.y)
		{
			//then the star is successfully delivered to trading post and sold. application is done!
			successfullySoldStar = true;
		}
		if (Character.energy > 1 && currentTargetNode == starTargetNode)
		{ //this is what starts the character movement, and it waits a bit of time so that it does not move as soon as the application has started.
			if (waitTime >= 160)
			{
				Character.state = EntityState::MOVING_TO_STAR;
			}
		}
		if (lastIndex < 0)
		{
			Character.state = EntityState::IDLE;
		}
	}
	else
	{
		Character.state = EntityState::IDLE;
	}
}

void Level::ResetAllNodesForNewPath()
{
	for (int x = 0; x < NodeRow; x++)
	{
		for (int y = 0; y < NodeColumn; y++)
		{
			tiles[x][y].parent = nullptr;
			tiles[x][y].visited = false;
			tiles[x][y].fCost = INFINITY;
			tiles[x][y].gCost = INFINITY;
			tiles[x][y].hCost = INFINITY;
			tiles[x][y].position = { (float)x * (NodeSize + 1),(float)y * (NodeSize + 1) };
		}
	}
	foundPath.clear();
	openList.clear();

	AStarAlgorithm(getTile(Character.position), currentTargetNode);
	FindPath(getTile(Character.position), currentTargetNode);

	lastIndex = foundPath.size() - 1;
	waitTime = 0;
}

void Level::MoveCharacter()
{
	if (waitTime >= 50)
	{
		if (lastIndex > -1)
		{
			Character.position.x = foundPath[lastIndex].x;
			Character.position.y = foundPath[lastIndex].y;
			lastIndex--;
			waitTime = 0;
			if (currentTargetNode == tradingNode)
			{
				Character.energy--;
			}
		}
	}
}

bool Level::ArrivedOnTargetPos(StarChaser Character, PathNode* targetNode)
{
	if (currentTargetNode == targetNode && Character.position.x == targetNode->position.x && Character.position.y == targetNode->position.y)
	{
		return true;
	}
	else return false;
}

Texture2D texture;
Texture2D Level::rock;
Texture2D Level::path;
Texture2D Level::s_star;
Texture2D Level::s_tradingpost;
Texture2D Level::s_spaceship;
Texture2D StarChaser::moving;
Texture2D StarChaser::idle;
Texture2D StarChaser::searching;
Texture2D StarChaser::tired;

void Level::draw()
{
	for (int x = 0; x < NodeRow; x++)
	{
		for (int y = 0; y < NodeColumn; y++)
		{
			texture = path;
			if (tiles[x][y].blocked)
			{
				texture = rock;
			}
			else texture = path;

			DrawTextureEx(texture, tiles[x][y].position, 0.0f, spriteScale, WHITE);
			DrawTextureEx(s_star, Star.position, 0.0f, spriteScale * 0.9, WHITE);
			DrawTextureEx(s_spaceship, Spaceship.position, 0.0f, spriteScale, WHITE);
			DrawTextureEx(s_tradingpost, TradingPost.position, 0.0f, spriteScale, WHITE);
		}
	}
	
	if (currentTargetNode != nullptr)
	{
		PathNode* targetedPointer = currentTargetNode;
		while (targetedPointer->parent != nullptr)
		{
			DrawCircle(targetedPointer->position.x + NodeSize / 2, targetedPointer->position.y + NodeSize / 2, 10,DARKBLUE);
			targetedPointer = targetedPointer->parent;
		}
	}

	Character.draw();
}

Texture2D characterSprite;
void StarChaser::draw()
{
	if (state == EntityState::IDLE)
	{
		characterSprite = idle;
	}
	
	if (state == EntityState::TIRED)
	{
		characterSprite = tired;
	}
	
	if (state == EntityState::MOVING_TO_STAR || state == EntityState::MOVING_TO_TRADE)
	{
		characterSprite = moving;
	}

	DrawTextureEx(characterSprite, position, 0.0f, spriteScale, WHITE);
}
