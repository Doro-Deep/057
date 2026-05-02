#ifndef GAME_H
#define GAME_H

#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include <random>

#include "Player.h"
#include "Bullet.h"
#include "Enemy.h"
#include "EnemyBullet.h"
#include "PowerUp.h"
#include "Boss.h"
#include "LevelConfig.h"

// 游戏状态枚举
enum class GameState
{
    MENU,
    PLAYING,
    PAUSED,
    GAME_OVER,
    BOSS_STAGE,
    VICTORY
};

class Game
{
public:
    Game();
    ~Game();
    
    void run();
    
private:
    // 窗口设置
    sf::RenderWindow m_window;
    const sf::Vector2u m_windowSize;
    const float m_gameSpeed;
    
    // 游戏状态
    GameState m_currentState;
    int m_score;
    int m_highScore;
    int m_lives;
    int m_level;
    int m_enemiesKilled;
    int m_enemiesToBoss;
    
    // 游戏对象
    std::unique_ptr<Player> m_player;
    std::vector<std::unique_ptr<Bullet>> m_playerBullets;
    std::vector<std::unique_ptr<EnemyBullet>> m_enemyBullets;
    std::vector<std::unique_ptr<Enemy>> m_enemies;
    std::vector<std::unique_ptr<PowerUp>> m_powerUps;
    std::unique_ptr<Boss> m_boss;
    
    // 计时器
    float m_enemySpawnTimer;
    float m_powerUpSpawnTimer;
    float m_shootTimer;
    
    // 随机数生成器
    std::mt19937 m_rng;
    std::uniform_int_distribution<int> m_xDist;
    
    // 关卡配置管理器
    LevelConfig m_levelConfig;
    
    // 字体和文本
    sf::Font m_font;
    sf::Text m_scoreText;
    sf::Text m_livesText;
    sf::Text m_levelText;
    sf::Text m_menuText;
    sf::Text m_gameOverText;
    sf::Text m_victoryText;
    sf::Text m_highScoreText;
    
    // 游戏循环函数
    void processEvents();
    void update(sf::Time deltaTime);
    void render();
    
    // 游戏状态更新
    void updateMenu(sf::Time deltaTime);
    void updatePlaying(sf::Time deltaTime);
    void updateBossStage(sf::Time deltaTime);
    void updateGameOver(sf::Time deltaTime);
    void updateVictory(sf::Time deltaTime);
    
    // 游戏对象管理
    void spawnEnemy();
    void spawnPowerUp();
    void spawnBoss();
    void clearAllEnemies();
    
    // 碰撞检测
    void checkCollisions();
    bool checkSpriteCollision(const sf::FloatRect& rect1, const sf::FloatRect& rect2);
    
    // 新版碰撞检测（使用ICollidable接口）
    bool checkCollision(const ICollidable& obj1, const ICollidable& obj2);
    
    // 游戏状态管理
    void resetGame();
    void gameOver();
    void victory();
    
    // UI更新
    void updateUI();
    void initText(sf::Text& text, const std::string& string, unsigned int size, sf::Color color, float x, float y);
};

#endif // GAME_H
