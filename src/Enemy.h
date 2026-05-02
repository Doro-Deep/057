#ifndef ENEMY_H
#define ENEMY_H

#include <SFML/Graphics.hpp>

class Enemy
{
public:
    enum class Type
    {
        ASTEROID_SMALL,
        ASTEROID_MEDIUM,
        ASTEROID_LARGE,
        DRONE,
        ADVANCED_DRONE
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
    
    // 初始化
    void initShape();
    void setPropertiesByType();
    
    // 特殊行为
    void updateDroneBehavior(sf::Time deltaTime);
};

#endif // ENEMY_H
