#ifndef BOSS_H
#define BOSS_H

#include <SFML/Graphics.hpp>
#include <vector>
#include "Collision.h"

class Boss : public ICollidable
{
public:
    enum class Phase
    {
        PHASE_1,
        PHASE_2,
        PHASE_3,
        DEFEATED
    };
    
    Boss(float x, float y, int level = 1);
    ~Boss();
    
    void update(sf::Time deltaTime, const sf::Vector2f& playerPosition);
    void draw(sf::RenderWindow& window);
    
    // 位置和边界
    sf::Vector2f getPosition() const;
    void setPosition(float x, float y);
    sf::FloatRect getBounds() const;
    bool isDefeated() const;
    
    // 生命值
    int getHealth() const;
    int getMaxHealth() const;
    void setHealth(int health);
    void takeDamage(int damage);
    
    // 阶段
    Phase getPhase() const;
    int getLevel() const;
    
    // 射击相关
    bool canShoot() const;
    void resetShootTimer();
    float getShootCooldown() const;
    std::vector<sf::Vector2f> getShootPositions() const;
    
    // 游戏区域
    void setGameBounds(float left, float top, float width, float height);
    
    // ICollidable接口实现
    sf::FloatRect getCollisionBounds() const override { return getBounds(); }
    bool isCircular() const override { return false; } // Boss是三角形，不是圆形
    
private:
    // 使用形状而不是精灵
    sf::ConvexShape m_shape;
    sf::RectangleShape m_healthBarBackground;
    sf::RectangleShape m_healthBar;
    
    // 属性
    int m_level;
    int m_health;
    int m_maxHealth;
    float m_speed;
    Phase m_currentPhase;
    
    // 移动方向
    sf::Vector2f m_direction;
    float m_moveTimer;
    float m_moveInterval;
    
    // 射击
    float m_shootCooldown;
    float m_shootTimer;
    bool m_canShoot;
    
    // 游戏区域边界
    sf::FloatRect m_gameBounds;
    
    // 初始化
    void initShape();
    void initHealthBar();
    void setPropertiesByLevel();
    void updatePhase();
    
    // 移动
    void updateMovement(sf::Time deltaTime);
    void changeDirection();
    
    // 绘制
    void drawHealthBar(sf::RenderWindow& window);
    void updateHealthBarPosition();
};

#endif // BOSS_H
