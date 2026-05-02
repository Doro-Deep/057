#ifndef POWER_UP_H
#define POWER_UP_H

#include <SFML/Graphics.hpp>
#include "Collision.h"

class PowerUp : public ICollidable
{
public:
    enum class Type
    {
        WEAPON_UPGRADE,
        HEALTH,
        SCORE_BOOST,
        SHIELD
    };
    
    PowerUp(float x, float y, Type type = Type::WEAPON_UPGRADE);
    ~PowerUp();
    
    void update(sf::Time deltaTime);
    void draw(sf::RenderWindow& window);
    
    // 位置和边界
    sf::Vector2f getPosition() const;
    sf::FloatRect getBounds() const;
    bool isOffScreen() const;
    
    // 属性
    Type getType() const;
    int getValue() const;
    void setValue(int value);
    
    // 游戏区域
    void setGameBounds(float top, float bottom);
    
    // ICollidable接口实现
    sf::FloatRect getCollisionBounds() const override { return getBounds(); }
    bool isCircular() const override { return true; } // 能量核心是圆形
    
private:
    // 使用形状而不是精灵
    sf::CircleShape m_shape;
    
    // 属性
    Type m_type;
    int m_value;
    float m_speed;
    
    // 动画效果
    float m_rotationSpeed;
    float m_scaleTimer;
    bool m_scalingUp;
    float m_baseScale;
    
    // 游戏区域边界
    float m_topBound;
    float m_bottomBound;
    
    // 初始化
    void initShape();
    void setPropertiesByType();
    
    // 动画
    void updateAnimation(sf::Time deltaTime);
};

#endif // POWER_UP_H
