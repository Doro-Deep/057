#ifndef ENEMY_BULLET_H
#define ENEMY_BULLET_H

#include <SFML/Graphics.hpp>
#include "Collision.h"

class EnemyBullet : public ICollidable
{
public:
    enum class Type
    {
        NORMAL,
        FAST,
        LARGE
    };
    
    EnemyBullet(float x, float y, Type type = Type::NORMAL);
    ~EnemyBullet();
    
    void update(sf::Time deltaTime);
    void draw(sf::RenderWindow& window);
    
    // 位置和边界
    sf::Vector2f getPosition() const;
    sf::FloatRect getBounds() const;
    bool isOffScreen() const;
    
    // 属性
    int getDamage() const;
    void setDamage(int damage);
    Type getType() const;
    
    // 游戏区域
    void setGameBounds(float top, float bottom);
    
    // ICollidable接口实现
    sf::FloatRect getCollisionBounds() const override { return getBounds(); }
    bool isCircular() const override { return true; } // 敌人子弹是圆形
    
private:
    // 使用形状而不是精灵
    sf::CircleShape m_shape;
    
    // 属性
    Type m_type;
    float m_speed;
    int m_damage;
    sf::Vector2f m_direction;
    
    // 游戏区域边界
    float m_topBound;
    float m_bottomBound;
    
    // 初始化
    void initShape();
    void setPropertiesByType();
};

#endif // ENEMY_BULLET_H
