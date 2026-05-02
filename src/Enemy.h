#ifndef ENEMY_H
#define ENEMY_H

#include <SFML/Graphics.hpp>
#include "Collision.h"

class Enemy : public ICollidable
{
public:
    enum class Type
    {
        ASTEROID_SMALL,
        ASTEROID_MEDIUM,
        ASTEROID_LARGE,
        DRONE,
        ADVANCED_DRONE,
        SCOUT,      // 快速侦察机
        HEAVY,      // 重型装甲机
        SUICIDE     // 自爆机
    };
    
    Enemy(float x, float y, Type type = Type::ASTEROID_SMALL);
    ~Enemy();
    
    void update(sf::Time deltaTime);
    void draw(sf::RenderWindow& window);
    
    // 位置和边界
    sf::Vector2f getPosition() const;
    void setPosition(float x, float y);
    sf::FloatRect getBounds() const;
    bool isOffScreen() const;
    
    // 属性
    int getHealth() const;
    void setHealth(int health);
    void takeDamage(int damage);
    bool isAlive() const;
    int getScore() const;
    Type getType() const;
    float getSpeed() const;
    
    // 射击相关
    bool canShoot() const;
    void resetShootTimer();
    float getShootCooldown() const;
    
    // 游戏区域
    void setGameBounds(float top, float bottom, float left, float right);
    
    // 目标位置（用于追踪型敌人）
    void setTargetPosition(const sf::Vector2f& target) { m_targetPosition = target; }
    sf::Vector2f getTargetPosition() const { return m_targetPosition; }
    
    // ICollidable接口实现
    sf::FloatRect getCollisionBounds() const override { return getBounds(); }
    bool isCircular() const override { return m_useCircle; }
    
private:
    // 使用形状而不是精灵
    sf::CircleShape m_circleShape;  // 用于陨石
    sf::RectangleShape m_rectShape; // 用于无人机
    bool m_useCircle;               // 是否使用圆形
    
    // 属性
    Type m_type;
    float m_speed;
    int m_health;
    int m_maxHealth;
    int m_score;
    
    // 移动方向
    sf::Vector2f m_direction;
    float m_rotationSpeed;
    
    // 射击
    float m_shootCooldown;
    float m_shootTimer;
    bool m_canShoot;
    
    // 游戏区域边界
    float m_topBound;
    float m_bottomBound;
    float m_leftBound;
    float m_rightBound;
    
    // 目标位置（用于追踪型敌人）
    sf::Vector2f m_targetPosition;
    
    // 初始化
    void initShape();
    void setPropertiesByType();
    
    // 特殊行为
    void updateDroneBehavior(sf::Time deltaTime);
    void updateScoutBehavior(sf::Time deltaTime);   // 快速侦察机行为
    void updateHeavyBehavior(sf::Time deltaTime);   // 重型装甲机行为
    void updateSuicideBehavior(sf::Time deltaTime); // 自爆机行为
};

#endif // ENEMY_H
