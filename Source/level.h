#pragma once
#include "raylib.h"
#include "raymath.h"
#include <vector>
#include <array>

static const int NodeRow = 24;
static const int NodeColumn = 12;
static const int NodeSize = 64;
static constexpr float spriteScale = 4.0f;


struct PathNode
{
	int id;
	PathNode* parent;
	Vector2 position;
	bool blocked;
	bool visited;
	float fCost;
	float gCost; 
	float hCost; 
	std::vector<PathNode*>neighborsVec;
};

enum class EntityState
{
	MOVING_TO_STAR, MOVING_TO_TRADE, IDLE, TIRED
};

class Level;

class Entity
{
public:

	Vector2 position;
	bool shouldReset;
	static Texture2D texture;
	
	virtual	~Entity() = default;
};

class StarChaser : public Entity
{
private:
	static constexpr float movingSpeed = 50.0f;

public:
	void draw();

	EntityState state = EntityState::IDLE;
	int energy = 5;
	
	static Texture2D idle;
	static Texture2D moving;
	static Texture2D searching;
	static Texture2D tired;

	virtual	~StarChaser() = default;
};

class Level 
{	
	StarChaser Character;
	
	int indexR;
	int indexC;	
	int starIndexR;
	int starIndexC;	
	int shipIndexR;
	int shipIndexC;	
	int tradeIndexR;
	int tradeIndexC;
	void resetEntityPosition();
	bool changedMapLayout = false;

	std::array<std::array<PathNode, NodeColumn >, NodeRow > tiles;

public:
	Entity Spaceship;
	Entity TradingPost;
	Entity Star;

	PathNode* currentTargetNode;
	PathNode* startNode;
	PathNode* starTargetNode;
	PathNode* tradingNode;
	PathNode* spaceshipNode;

	static Texture2D rock;
	static Texture2D path;
	static Texture2D s_star;
	static Texture2D s_tradingpost;
	static Texture2D s_spaceship;

	void reset();
	void update();
	void draw();

	PathNode* getTile(Vector2 pos);
	void AStarAlgorithm(PathNode* start, PathNode* target);
	float returnH(PathNode* current, PathNode* target);

private:

	void FindPath(PathNode* start, PathNode* end);
	std::vector<Vector2>foundPath;

	int waitTime;
	int lastIndex;
    std::vector<PathNode*> openList;

	bool successfullySoldStar;
	void MoveCharacter();
	bool ArrivedOnTargetPos(StarChaser Character, PathNode* targetNode);
	void ResetAllNodesForNewPath();
};