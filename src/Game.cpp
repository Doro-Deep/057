#include "Game.h"
#include <iostream>
#include <cmath>

Game::Game()
    : m_window(sf::VideoMode(480, 800), "星际飞船突围战")
    , m_windowSize(480, 800)
    , m_gameSpeed(1.0f)
    , m_currentState(GameState::MENU)
    , m_score(0)
    , m_highScore(0)
    , m_lives(3)
    , m_level(1)
    , m_enemiesKilled(0)
    , m_enemiesToBoss(20)
    , m_enemySpawnTimer(0.0f)
    , m_powerUpSpawnTimer(0.0f)
    , m_shootTimer(0.0f)
{
    // 初始化随机数生成器
    std::random_device rd;
    m_rng.seed(rd());
    m_xDist = std::uniform_int_distribution<int>(50, m_windowSize.x - 50);
    
    // 加载字体
    if (!m_font.loadFromFile("C:/Windows/Fonts/arial.ttf"))
    {
        std::cerr << "Warning: Could not load font, using default" << std::endl;
    }
    
    // 初始化文本
    initText(m_scoreText, "分数: 0", 24, sf::Color::White, 20.0f, 20.0f);
    initText(m_livesText, "生命: 3", 24, sf::Color::White, 20.0f, 50.0f);
    initText(m_levelText, "关卡: 1", 24, sf::Color::White, 20.0f, 80.0f);
    
    initText(m_menuText, "按 空格键 开始游戏\n方向键/WASD 移动\n自动射击", 28, sf::Color::White, 
              m_windowSize.x / 2.0f - 150.0f, m_windowSize.y / 2.0f - 100.0f);
    
    initText(m_gameOverText, "游戏结束\n按 空格键 重新开始", 36, sf::Color::Red, 
              m_windowSize.x / 2.0f - 150.0f, m_windowSize.y / 2.0f - 100.0f);
    
    initText(m_victoryText, "恭喜你！胜利了！\n按 空格键 重新开始", 36, sf::Color::Green, 
              m_windowSize.x / 2.0f - 180.0f, m_windowSize.y / 2.0f - 100.0f);
    
    initText(m_highScoreText, "最高分: 0", 24, sf::Color::Yellow, 
              m_windowSize.x / 2.0f - 70.0f, m_windowSize.y / 2.0f + 50.0f);
    
    // 创建玩家
    m_player = std::make_unique<Player>(m_windowSize.x, m_windowSize.y);
    m_player->setGameBounds(0, 0, m_windowSize.x, m_windowSize.y);
    
    // 设置窗口帧率
    m_window.setFramerateLimit(60);
}

Game::~Game()
{
}

void Game::run()
{
    sf::Clock clock;
    sf::Time timeSinceLastUpdate = sf::Time::Zero;
    sf::Time timePerFrame = sf::seconds(1.0f / 60.0f);
    
    while (m_window.isOpen())
    {
        sf::Time elapsedTime = clock.restart();
        timeSinceLastUpdate += elapsedTime;
        
        while (timeSinceLastUpdate > timePerFrame)
        {
            timeSinceLastUpdate -= timePerFrame;
            processEvents();
            update(timePerFrame);
        }
        
        render();
    }
}

void Game::processEvents()
{
    sf::Event event;
    while (m_window.pollEvent(event))
    {
        switch (event.type)
        {
            case sf::Event::Closed:
                m_window.close();
                break;
                
            case sf::Event::KeyPressed:
                if (event.key.code == sf::Keyboard::Space)
                {
                    switch (m_currentState)
                    {
                        case GameState::MENU:
                            resetGame();
                            m_currentState = GameState::PLAYING;
                            break;
                            
                        case GameState::GAME_OVER:
                        case GameState::VICTORY:
                            resetGame();
                            m_currentState = GameState::PLAYING;
                            break;
                            
                        default:
                            break;
                    }
                }
                else if (event.key.code == sf::Keyboard::Escape)
                {
                    m_window.close();
                }
                break;
                
            default:
                break;
        }
    }
}

void Game::update(sf::Time deltaTime)
{
    switch (m_currentState)
    {
        case GameState::MENU:
            updateMenu(deltaTime);
            break;
            
        case GameState::PLAYING:
            updatePlaying(deltaTime);
            break;
            
        case GameState::BOSS_STAGE:
            updateBossStage(deltaTime);
            break;
            
        case GameState::GAME_OVER:
            updateGameOver(deltaTime);
            break;
            
        case GameState::VICTORY:
            updateVictory(deltaTime);
            break;
            
        default:
            break;
    }
}

void Game::render()
{
    m_window.clear(sf::Color(20, 20, 40));
    
    switch (m_currentState)
    {
        case GameState::MENU:
            m_window.draw(m_menuText);
            m_window.draw(m_highScoreText);
            break;
            
        case GameState::PLAYING:
        case GameState::BOSS_STAGE:
            // 绘制玩家
            if (m_player)
            {
                m_player->draw(m_window);
            }
            
            // 绘制玩家子弹
            for (const auto& bullet : m_playerBullets)
            {
                bullet->draw(m_window);
            }
            
            // 绘制敌人
            for (const auto& enemy : m_enemies)
            {
                enemy->draw(m_window);
            }
            
            // 绘制敌人子弹
            for (const auto& bullet : m_enemyBullets)
            {
                bullet->draw(m_window);
            }
            
            // 绘制能量核心
            for (const auto& powerUp : m_powerUps)
            {
                powerUp->draw(m_window);
            }
            
            // 绘制Boss
            if (m_boss && !m_boss->isDefeated())
            {
                m_boss->draw(m_window);
            }
            
            // 绘制UI
            m_window.draw(m_scoreText);
            m_window.draw(m_livesText);
            m_window.draw(m_levelText);
            break;
            
        case GameState::GAME_OVER:
            m_window.draw(m_gameOverText);
            m_window.draw(m_highScoreText);
            break;
            
        case GameState::VICTORY:
            m_window.draw(m_victoryText);
            m_window.draw(m_highScoreText);
            break;
            
        default:
            break;
    }
    
    m_window.display();
}

void Game::updateMenu(sf::Time deltaTime)
{
    // 菜单状态下不需要更新太多
}

void Game::updatePlaying(sf::Time deltaTime)
{
    float deltaSeconds = deltaTime.asSeconds();
    
    // 更新玩家
    if (m_player)
    {
        m_player->update(deltaTime, m_window);
    }
    
    // 自动射击
    if (m_player && m_player->canShoot())
    {
        sf::Vector2f playerPos = m_player->getPosition();
        int weaponLevel = m_player->getWeaponLevel();
        
        // 根据武器等级发射不同数量的子弹
        switch (weaponLevel)
        {
            case 1:
                // 单发射击
                m_playerBullets.push_back(std::make_unique<Bullet>(playerPos.x, playerPos.y, Bullet::Type::NORMAL));
                break;
                
            case 2:
                // 双发射击
                m_playerBullets.push_back(std::make_unique<Bullet>(playerPos.x - 15.0f, playerPos.y, Bullet::Type::DOUBLE));
                m_playerBullets.push_back(std::make_unique<Bullet>(playerPos.x + 15.0f, playerPos.y, Bullet::Type::DOUBLE));
                break;
                
            case 3:
                // 三发射击
                m_playerBullets.push_back(std::make_unique<Bullet>(playerPos.x - 20.0f, playerPos.y, Bullet::Type::TRIPLE));
                m_playerBullets.push_back(std::make_unique<Bullet>(playerPos.x, playerPos.y, Bullet::Type::TRIPLE));
                m_playerBullets.push_back(std::make_unique<Bullet>(playerPos.x + 20.0f, playerPos.y, Bullet::Type::TRIPLE));
                break;
                
            default:
                // 高级武器：激光
                m_playerBullets.push_back(std::make_unique<Bullet>(playerPos.x - 25.0f, playerPos.y, Bullet::Type::LASER));
                m_playerBullets.push_back(std::make_unique<Bullet>(playerPos.x, playerPos.y, Bullet::Type::LASER));
                m_playerBullets.push_back(std::make_unique<Bullet>(playerPos.x + 25.0f, playerPos.y, Bullet::Type::LASER));
                break;
        }
        
        m_player->resetShootTimer();
    }
    
    // 获取当前关卡配置
    const LevelData& levelData = m_levelConfig.getLevel(m_level);
    
    // 更新敌人生成
    m_enemySpawnTimer += deltaSeconds;
    float spawnInterval = levelData.enemySpawnInterval;
    
    if (m_enemySpawnTimer >= spawnInterval)
    {
        spawnEnemy();
        m_enemySpawnTimer = 0.0f;
    }
    
    // 更新能量核心生成
    m_powerUpSpawnTimer += deltaSeconds;
    if (m_powerUpSpawnTimer >= levelData.powerUpSpawnInterval)
    {
        spawnPowerUp();
        m_powerUpSpawnTimer = 0.0f;
    }
    
    // 更新玩家子弹
    for (auto it = m_playerBullets.begin(); it != m_playerBullets.end(); )
    {
        (*it)->update(deltaTime);
        (*it)->setGameBounds(0, m_windowSize.y);
        
        if ((*it)->isOffScreen())
        {
            it = m_playerBullets.erase(it);
        }
        else
        {
            ++it;
        }
    }
    
    // 更新敌人
    for (auto it = m_enemies.begin(); it != m_enemies.end(); )
    {
        // 为自爆机更新玩家位置
        if (m_player && (*it)->getType() == Enemy::Type::SUICIDE)
        {
            (*it)->setTargetPosition(m_player->getPosition());
        }
        
        (*it)->update(deltaTime);
        (*it)->setGameBounds(0, m_windowSize.y, 0, m_windowSize.x);
        
        // 检查敌人是否可以射击
        if ((*it)->canShoot())
        {
            sf::Vector2f enemyPos = (*it)->getPosition();
            m_enemyBullets.push_back(std::make_unique<EnemyBullet>(enemyPos.x, enemyPos.y));
            (*it)->resetShootTimer();
        }
        
        if ((*it)->isOffScreen())
        {
            it = m_enemies.erase(it);
        }
        else
        {
            ++it;
        }
    }
    
    // 更新敌人子弹
    for (auto it = m_enemyBullets.begin(); it != m_enemyBullets.end(); )
    {
        (*it)->update(deltaTime);
        (*it)->setGameBounds(0, m_windowSize.y);
        
        if ((*it)->isOffScreen())
        {
            it = m_enemyBullets.erase(it);
        }
        else
        {
            ++it;
        }
    }
    
    // 更新能量核心
    for (auto it = m_powerUps.begin(); it != m_powerUps.end(); )
    {
        (*it)->update(deltaTime);
        (*it)->setGameBounds(0, m_windowSize.y);
        
        if ((*it)->isOffScreen())
        {
            it = m_powerUps.erase(it);
        }
        else
        {
            ++it;
        }
    }
    
    // 碰撞检测
    checkCollisions();
    
    // 检查是否进入Boss阶段（使用LevelConfig中的配置）
    const LevelData& levelData = m_levelConfig.getLevel(m_level);
    if (m_enemiesKilled >= levelData.enemiesToBoss)
    {
        spawnBoss();
        m_currentState = GameState::BOSS_STAGE;
    }
    
    // 检查游戏结束
    if (!m_player || !m_player->isAlive())
    {
        gameOver();
    }
    
    // 更新UI
    updateUI();
}

void Game::updateBossStage(sf::Time deltaTime)
{
    float deltaSeconds = deltaTime.asSeconds();
    
    // 更新玩家
    if (m_player)
    {
        m_player->update(deltaTime, m_window);
    }
    
    // 自动射击
    if (m_player && m_player->canShoot())
    {
        sf::Vector2f playerPos = m_player->getPosition();
        int weaponLevel = m_player->getWeaponLevel();
        
        // 根据武器等级发射不同数量的子弹
        switch (weaponLevel)
        {
            case 1:
                m_playerBullets.push_back(std::make_unique<Bullet>(playerPos.x, playerPos.y, Bullet::Type::NORMAL));
                break;
                
            case 2:
                m_playerBullets.push_back(std::make_unique<Bullet>(playerPos.x - 15.0f, playerPos.y, Bullet::Type::DOUBLE));
                m_playerBullets.push_back(std::make_unique<Bullet>(playerPos.x + 15.0f, playerPos.y, Bullet::Type::DOUBLE));
                break;
                
            case 3:
                m_playerBullets.push_back(std::make_unique<Bullet>(playerPos.x - 20.0f, playerPos.y, Bullet::Type::TRIPLE));
                m_playerBullets.push_back(std::make_unique<Bullet>(playerPos.x, playerPos.y, Bullet::Type::TRIPLE));
                m_playerBullets.push_back(std::make_unique<Bullet>(playerPos.x + 20.0f, playerPos.y, Bullet::Type::TRIPLE));
                break;
                
            default:
                m_playerBullets.push_back(std::make_unique<Bullet>(playerPos.x - 25.0f, playerPos.y, Bullet::Type::LASER));
                m_playerBullets.push_back(std::make_unique<Bullet>(playerPos.x, playerPos.y, Bullet::Type::LASER));
                m_playerBullets.push_back(std::make_unique<Bullet>(playerPos.x + 25.0f, playerPos.y, Bullet::Type::LASER));
                break;
        }
        
        m_player->resetShootTimer();
    }
    
    // 更新Boss
    if (m_boss && !m_boss->isDefeated())
    {
        sf::Vector2f playerPos = m_player ? m_player->getPosition() : sf::Vector2f(m_windowSize.x / 2.0f, m_windowSize.y / 2.0f);
        m_boss->update(deltaTime, playerPos);
        
        // Boss射击
        if (m_boss->canShoot())
        {
            std::vector<sf::Vector2f> shootPositions = m_boss->getShootPositions();
            for (const auto& pos : shootPositions)
            {
                m_enemyBullets.push_back(std::make_unique<EnemyBullet>(pos.x, pos.y, EnemyBullet::Type::LARGE));
            }
            m_boss->resetShootTimer();
        }
    }
    
    // 检查Boss是否被击败
    if (m_boss && m_boss->isDefeated())
    {
        // 获取当前关卡配置
        const LevelData& levelData = m_levelConfig.getLevel(m_level);
        
        // 增加分数
        m_score += 500 * m_level;
        
        // 进入下一关（支持无限关卡）
        m_level++;
        m_enemiesKilled = 0;
        
        // 获取下一关的配置（LevelConfig会自动处理超过配置的关卡）
        const LevelData& nextLevelData = m_levelConfig.getLevel(m_level);
        m_enemiesToBoss = nextLevelData.enemiesToBoss;
        
        m_boss.reset();
        clearAllEnemies();
        m_currentState = GameState::PLAYING;
        
        // 注意：不再有固定的胜利条件，玩家可以无限挑战
        // 每个关卡的难度会逐渐递增
    }
    
    // 更新玩家子弹
    for (auto it = m_playerBullets.begin(); it != m_playerBullets.end(); )
    {
        (*it)->update(deltaTime);
        (*it)->setGameBounds(0, m_windowSize.y);
        
        if ((*it)->isOffScreen())
        {
            it = m_playerBullets.erase(it);
        }
        else
        {
            ++it;
        }
    }
    
    // 更新敌人子弹
    for (auto it = m_enemyBullets.begin(); it != m_enemyBullets.end(); )
    {
        (*it)->update(deltaTime);
        (*it)->setGameBounds(0, m_windowSize.y);
        
        if ((*it)->isOffScreen())
        {
            it = m_enemyBullets.erase(it);
        }
        else
        {
            ++it;
        }
    }
    
    // 碰撞检测
    checkCollisions();
    
    // 检查游戏结束
    if (!m_player || !m_player->isAlive())
    {
        gameOver();
    }
    
    // 更新UI
    updateUI();
}

void Game::updateGameOver(sf::Time deltaTime)
{
    // 游戏结束状态
}

void Game::updateVictory(sf::Time deltaTime)
{
    // 胜利状态
}

void Game::spawnEnemy()
{
    int x = m_xDist(m_rng);
    
    // 使用LevelConfig根据权重选择敌人类型
    int typeIndex = m_levelConfig.selectEnemyType(m_level);
    
    // 将LevelConfig的敌人类型索引转换为Enemy::Type
    Enemy::Type enemyType;
    switch (typeIndex)
    {
        case LevelConfig::ASTEROID_SMALL:
            enemyType = Enemy::Type::ASTEROID_SMALL;
            break;
        case LevelConfig::ASTEROID_MEDIUM:
            enemyType = Enemy::Type::ASTEROID_MEDIUM;
            break;
        case LevelConfig::ASTEROID_LARGE:
            enemyType = Enemy::Type::ASTEROID_LARGE;
            break;
        case LevelConfig::DRONE:
            enemyType = Enemy::Type::DRONE;
            break;
        case LevelConfig::ADVANCED_DRONE:
            enemyType = Enemy::Type::ADVANCED_DRONE;
            break;
        case LevelConfig::SCOUT:
            enemyType = Enemy::Type::SCOUT;
            break;
        case LevelConfig::HEAVY:
            enemyType = Enemy::Type::HEAVY;
            break;
        case LevelConfig::SUICIDE:
            enemyType = Enemy::Type::SUICIDE;
            break;
        default:
            enemyType = Enemy::Type::ASTEROID_SMALL;
            break;
    }
    
    auto enemy = std::make_unique<Enemy>(x, -50.0f, enemyType);
    
    // 如果是自爆机，设置玩家位置作为目标
    if (m_player && enemyType == Enemy::Type::SUICIDE)
    {
        enemy->setTargetPosition(m_player->getPosition());
    }
    
    m_enemies.push_back(std::move(enemy));
}

void Game::spawnPowerUp()
{
    int x = m_xDist(m_rng);
    
    // 随机生成不同类型的能量核心
    static std::uniform_int_distribution<int> typeDist(0, 3);
    int typeIndex = typeDist(m_rng);
    
    PowerUp::Type powerUpType;
    switch (typeIndex)
    {
        case 0:
            powerUpType = PowerUp::Type::WEAPON_UPGRADE;
            break;
        case 1:
            powerUpType = PowerUp::Type::HEALTH;
            break;
        case 2:
            powerUpType = PowerUp::Type::SCORE_BOOST;
            break;
        default:
            powerUpType = PowerUp::Type::SHIELD;
            break;
    }
    
    m_powerUps.push_back(std::make_unique<PowerUp>(x, -30.0f, powerUpType));
}

void Game::spawnBoss()
{
    float x = m_windowSize.x / 2.0f;
    float y = 100.0f;
    
    m_boss = std::make_unique<Boss>(x, y, m_level);
    m_boss->setGameBounds(0, 0, m_windowSize.x, m_windowSize.y);
}

void Game::clearAllEnemies()
{
    m_enemies.clear();
    m_enemyBullets.clear();
    m_playerBullets.clear();
    m_powerUps.clear();
}

void Game::checkCollisions()
{
    // 玩家子弹与敌人的碰撞
    for (auto bulletIt = m_playerBullets.begin(); bulletIt != m_playerBullets.end(); )
    {
        bool bulletHit = false;
        
        // 检查与普通敌人的碰撞
        for (auto enemyIt = m_enemies.begin(); enemyIt != m_enemies.end(); )
        {
            if (checkCollision(**bulletIt, **enemyIt))
            {
                // 敌人受伤
                (*enemyIt)->takeDamage((*bulletIt)->getDamage());
                bulletHit = true;
                
                // 检查敌人是否死亡
                if (!(*enemyIt)->isAlive())
                {
                    // 增加分数
                    m_score += (*enemyIt)->getScore();
                    m_enemiesKilled++;
                    
                    // 移除敌人
                    enemyIt = m_enemies.erase(enemyIt);
                }
                else
                {
                    ++enemyIt;
                }
                break;
            }
            else
            {
                ++enemyIt;
            }
        }
        
        // 检查与Boss的碰撞
        if (!bulletHit && m_boss && !m_boss->isDefeated())
        {
            if (checkCollision(**bulletIt, *m_boss))
            {
                m_boss->takeDamage((*bulletIt)->getDamage());
                bulletHit = true;
            }
        }
        
        if (bulletHit)
        {
            bulletIt = m_playerBullets.erase(bulletIt);
        }
        else
        {
            ++bulletIt;
        }
    }
    
    // 敌人与玩家的碰撞
    if (m_player && !m_player->isInvincible())
    {
        for (auto enemyIt = m_enemies.begin(); enemyIt != m_enemies.end(); )
        {
            if (checkCollision(*m_player, **enemyIt))
            {
                // 玩家受伤
                m_player->decreaseLives();
                
                // 移除敌人
                enemyIt = m_enemies.erase(enemyIt);
            }
            else
            {
                ++enemyIt;
            }
        }
    }
    
    // 敌人子弹与玩家的碰撞
    if (m_player && !m_player->isInvincible())
    {
        for (auto bulletIt = m_enemyBullets.begin(); bulletIt != m_enemyBullets.end(); )
        {
            if (checkCollision(*m_player, **bulletIt))
            {
                // 玩家受伤
                m_player->decreaseLives();
                
                // 移除子弹
                bulletIt = m_enemyBullets.erase(bulletIt);
            }
            else
            {
                ++bulletIt;
            }
        }
    }
    
    // 能量核心与玩家的碰撞
    if (m_player)
    {
        for (auto powerUpIt = m_powerUps.begin(); powerUpIt != m_powerUps.end(); )
        {
            if (checkCollision(*m_player, **powerUpIt))
            {
                // 应用能量核心效果
                switch ((*powerUpIt)->getType())
                {
                    case PowerUp::Type::WEAPON_UPGRADE:
                        m_player->upgradeWeapon();
                        break;
                        
                    case PowerUp::Type::HEALTH:
                        if (m_player->getLives() < 5)
                        {
                            m_player->setLives(m_player->getLives() + 1);
                        }
                        break;
                        
                    case PowerUp::Type::SCORE_BOOST:
                        m_score += (*powerUpIt)->getValue();
                        break;
                        
                    case PowerUp::Type::SHIELD:
                        m_player->setInvincible(true);
                        m_player->setInvincibleTime((*powerUpIt)->getValue());
                        break;
                }
                
                // 移除能量核心
                powerUpIt = m_powerUps.erase(powerUpIt);
            }
            else
            {
                ++powerUpIt;
            }
        }
    }
}

bool Game::checkSpriteCollision(const sf::FloatRect& rect1, const sf::FloatRect& rect2)
{
    return rect1.intersects(rect2);
}

bool Game::checkCollision(const ICollidable& obj1, const ICollidable& obj2)
{
    return Collision::mixedCollision(
        obj1.getCollisionBounds(), obj1.isCircular(),
        obj2.getCollisionBounds(), obj2.isCircular()
    );
}

void Game::resetGame()
{
    m_score = 0;
    m_lives = 3;
    m_level = 1;
    m_enemiesKilled = 0;
    m_enemiesToBoss = 20;
    m_enemySpawnTimer = 0.0f;
    m_powerUpSpawnTimer = 0.0f;
    m_shootTimer = 0.0f;
    
    // 重置玩家
    m_player = std::make_unique<Player>(m_windowSize.x, m_windowSize.y);
    m_player->setGameBounds(0, 0, m_windowSize.x, m_windowSize.y);
    m_player->setLives(m_lives);
    m_player->resetWeaponLevel();
    
    // 清空所有敌人和子弹
    clearAllEnemies();
    
    // 重置Boss
    m_boss.reset();
    
    // 更新UI
    updateUI();
}

void Game::gameOver()
{
    m_currentState = GameState::GAME_OVER;
    
    // 更新最高分
    if (m_score > m_highScore)
    {
        m_highScore = m_score;
        m_highScoreText.setString("最高分: " + std::to_string(m_highScore));
    }
}

void Game::victory()
{
    m_currentState = GameState::VICTORY;
    
    // 更新最高分
    if (m_score > m_highScore)
    {
        m_highScore = m_score;
        m_highScoreText.setString("最高分: " + std::to_string(m_highScore));
    }
}

void Game::updateUI()
{
    m_scoreText.setString("分数: " + std::to_string(m_score));
    m_livesText.setString("生命: " + std::to_string(m_player ? m_player->getLives() : 0));
    m_levelText.setString("关卡: " + std::to_string(m_level));
}

void Game::initText(sf::Text& text, const std::string& string, unsigned int size, sf::Color color, float x, float y)
{
    text.setFont(m_font);
    text.setString(string);
    text.setCharacterSize(size);
    text.setFillColor(color);
    text.setPosition(x, y);
}
