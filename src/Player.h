#ifndef PLAYER_H
#define PLAYER_H

#include <SFML/Graphics.hpp>
#include "Collision.h"

class Player : public ICollidable
{
public:
    Player(float width, float height);
    ~Player();
    
    void update(sf::Time deltaTime, const sf::RenderWindow& window);
    void draw(sf::RenderWindow& window);
    
    // 位置相关
    sf::Vector2f getPosition() const;
    void setPosition(float x, float y);
    sf::FloatRect getBounds() const;
    
    // 生命值
    int getLives() const;
    void setLives(int lives);
    void decreaseLives();
    bool isAlive() const;
    
    // 武器等级
    int getWeaponLevel() const;
    void setWeaponLevel(int level);
    void upgradeWeapon();
    void resetWeaponLevel();
    
    // 无敌状态
    bool isInvincible() const;
    void setInvincible(bool invincible);
    float getInvincibleTime() const;
    void setInvincibleTime(float time);
    
    // 射击相关
    bool canShoot() const;
    void resetShootTimer();
    float getShootCooldown() const;
    
    // 游戏区域
    void setGameBounds(float left, float top, float width, float height);
    
    // ICollidable接口实现
    sf::FloatRect getCollisionBounds() const override { return getBounds(); }
    bool isCircular() const override { return false; } // 玩家飞船是三角形，不是圆形
    
private:
    // 使用形状而不是精灵
    sf::ConvexShape m_shape;
    
    // 属性
    int m_lives;
    int m_weaponLevel;
    float m_moveSpeed;
    
    // 无敌状态
    bool m_invincible;
    float m_invincibleTimer;
    float m_invincibleDuration;
    float m_blinkTimer;
    bool m_visible;
    
    // 射击
    float m_shootCooldown;
    float m_shootTimer;
    
    // 游戏区域边界
    sf::FloatRect m_gameBounds;
    
    // 初始化
    void initShape();
    
    // 边界检查
    void keepInBounds();
    
    // 闪烁效果
    void updateBlink(sf::Time deltaTime);
};

#endif // PLAYER_H
