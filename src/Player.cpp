#include "Player.h"
#include <cmath>

Player::Player(float width, float height)
    : m_lives(3)
    , m_weaponLevel(1)
    , m_moveSpeed(300.0f)
    , m_invincible(false)
    , m_invincibleTimer(0.0f)
    , m_invincibleDuration(3.0f)
    , m_blinkTimer(0.0f)
    , m_visible(true)
    , m_shootCooldown(0.3f)
    , m_shootTimer(0.0f)
{
    m_gameBounds = sf::FloatRect(0, 0, width, height);
    initShape();
}

Player::~Player()
{
}

void Player::update(sf::Time deltaTime, const sf::RenderWindow& window)
{
    float deltaSeconds = deltaTime.asSeconds();
    
    // 处理键盘输入移动
    sf::Vector2f movement(0.0f, 0.0f);
    
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left) || 
        sf::Keyboard::isKeyPressed(sf::Keyboard::A))
    {
        movement.x -= 1.0f;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right) || 
        sf::Keyboard::isKeyPressed(sf::Keyboard::D))
    {
        movement.x += 1.0f;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up) || 
        sf::Keyboard::isKeyPressed(sf::Keyboard::W))
    {
        movement.y -= 1.0f;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down) || 
        sf::Keyboard::isKeyPressed(sf::Keyboard::S))
    {
        movement.y += 1.0f;
    }
    
    // 标准化移动向量
    if (movement.x != 0.0f && movement.y != 0.0f)
    {
        float length = std::sqrt(movement.x * movement.x + movement.y * movement.y);
        movement.x /= length;
        movement.y /= length;
    }
    
    // 应用移动
    m_shape.move(movement * m_moveSpeed * deltaSeconds);
    
    // 保持在边界内
    keepInBounds();
    
    // 更新射击计时器
    if (m_shootTimer > 0.0f)
    {
        m_shootTimer -= deltaSeconds;
    }
    
    // 更新无敌状态
    if (m_invincible)
    {
        m_invincibleTimer -= deltaSeconds;
        if (m_invincibleTimer <= 0.0f)
        {
            m_invincible = false;
            m_visible = true;
        }
        else
        {
            updateBlink(deltaTime);
        }
    }
}

void Player::draw(sf::RenderWindow& window)
{
    if (m_visible)
    {
        window.draw(m_shape);
    }
}

sf::Vector2f Player::getPosition() const
{
    return m_shape.getPosition();
}

void Player::setPosition(float x, float y)
{
    m_shape.setPosition(x, y);
}

sf::FloatRect Player::getBounds() const
{
    return m_shape.getGlobalBounds();
}

int Player::getLives() const
{
    return m_lives;
}

void Player::setLives(int lives)
{
    m_lives = lives;
}

void Player::decreaseLives()
{
    if (m_lives > 0)
    {
        m_lives--;
        setInvincible(true);
    }
}

bool Player::isAlive() const
{
    return m_lives > 0;
}

int Player::getWeaponLevel() const
{
    return m_weaponLevel;
}

void Player::setWeaponLevel(int level)
{
    m_weaponLevel = level;
    
    // 根据武器等级调整射击冷却时间
    switch (m_weaponLevel)
    {
        case 1:
            m_shootCooldown = 0.3f;
            break;
        case 2:
            m_shootCooldown = 0.25f;
            break;
        case 3:
            m_shootCooldown = 0.2f;
            break;
        default:
            m_shootCooldown = 0.15f;
            break;
    }
}

void Player::upgradeWeapon()
{
    if (m_weaponLevel < 5)
    {
        m_weaponLevel++;
        setWeaponLevel(m_weaponLevel);
    }
}

void Player::resetWeaponLevel()
{
    m_weaponLevel = 1;
    setWeaponLevel(m_weaponLevel);
}

bool Player::isInvincible() const
{
    return m_invincible;
}

void Player::setInvincible(bool invincible)
{
    m_invincible = invincible;
    if (invincible)
    {
        m_invincibleTimer = m_invincibleDuration;
        m_blinkTimer = 0.0f;
    }
}

float Player::getInvincibleTime() const
{
    return m_invincibleTimer;
}

void Player::setInvincibleTime(float time)
{
    m_invincibleTimer = time;
}

bool Player::canShoot() const
{
    return m_shootTimer <= 0.0f;
}

void Player::resetShootTimer()
{
    m_shootTimer = m_shootCooldown;
}

float Player::getShootCooldown() const
{
    return m_shootCooldown;
}

void Player::setGameBounds(float left, float top, float width, float height)
{
    m_gameBounds = sf::FloatRect(left, top, width, height);
}

void Player::initShape()
{
    // 创建一个飞船形状（三角形）
    m_shape.setPointCount(3);
    
    // 定义三角形的三个顶点
    m_shape.setPoint(0, sf::Vector2f(0.0f, -25.0f));    // 顶部
    m_shape.setPoint(1, sf::Vector2f(-20.0f, 25.0f));  // 左下角
    m_shape.setPoint(2, sf::Vector2f(20.0f, 25.0f));   // 右下角
    
    // 设置颜色
    m_shape.setFillColor(sf::Color::Cyan);
    m_shape.setOutlineColor(sf::Color::White);
    m_shape.setOutlineThickness(2.0f);
    
    // 设置原点在中心
    m_shape.setOrigin(0.0f, 0.0f);
    
    // 设置初始位置在屏幕底部中央
    float initialX = m_gameBounds.left + m_gameBounds.width / 2.0f;
    float initialY = m_gameBounds.top + m_gameBounds.height - 80.0f;
    setPosition(initialX, initialY);
}

void Player::keepInBounds()
{
    sf::FloatRect bounds = m_shape.getGlobalBounds();
    sf::Vector2f position = m_shape.getPosition();
    
    // 左边界
    if (bounds.left < m_gameBounds.left)
    {
        position.x = m_gameBounds.left + bounds.width / 2.0f;
    }
    
    // 右边界
    if (bounds.left + bounds.width > m_gameBounds.left + m_gameBounds.width)
    {
        position.x = m_gameBounds.left + m_gameBounds.width - bounds.width / 2.0f;
    }
    
    // 上边界
    if (bounds.top < m_gameBounds.top)
    {
        position.y = m_gameBounds.top + bounds.height / 2.0f;
    }
    
    // 下边界
    if (bounds.top + bounds.height > m_gameBounds.top + m_gameBounds.height)
    {
        position.y = m_gameBounds.top + m_gameBounds.height - bounds.height / 2.0f;
    }
    
    m_shape.setPosition(position);
}

void Player::updateBlink(sf::Time deltaTime)
{
    m_blinkTimer += deltaTime.asSeconds();
    if (m_blinkTimer >= 0.1f)
    {
        m_visible = !m_visible;
        m_blinkTimer = 0.0f;
    }
}
