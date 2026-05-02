#include "Enemy.h"
#include <random>

Enemy::Enemy(float x, float y, Type type)
    : m_type(type)
    , m_speed(100.0f)
    , m_health(1)
    , m_maxHealth(1)
    , m_score(10)
    , m_direction(0.0f, 1.0f)
    , m_rotationSpeed(0.0f)
    , m_shootCooldown(2.0f)
    , m_shootTimer(0.0f)
    , m_canShoot(false)
    , m_topBound(0.0f)
    , m_bottomBound(0.0f)
    , m_leftBound(0.0f)
    , m_rightBound(0.0f)
    , m_useCircle(true)
{
    setPropertiesByType();
    initShape();
    setPosition(x, y);
}

Enemy::~Enemy()
{
}

void Enemy::update(sf::Time deltaTime)
{
    float deltaSeconds = deltaTime.asSeconds();
    
    // 更新射击计时器
    if (m_canShoot && m_shootTimer > 0.0f)
    {
        m_shootTimer -= deltaSeconds;
    }
    
    // 根据类型更新行为
    switch (m_type)
    {
        case Type::ASTEROID_SMALL:
        case Type::ASTEROID_MEDIUM:
        case Type::ASTEROID_LARGE:
            // 陨石简单向下移动并旋转
            if (m_useCircle)
            {
                m_circleShape.move(m_direction * m_speed * deltaSeconds);
                m_circleShape.rotate(m_rotationSpeed * deltaSeconds);
            }
            break;
            
        case Type::DRONE:
        case Type::ADVANCED_DRONE:
            updateDroneBehavior(deltaTime);
            break;
    }
}

void Enemy::draw(sf::RenderWindow& window)
{
    if (m_useCircle)
    {
        window.draw(m_circleShape);
    }
    else
    {
        window.draw(m_rectShape);
    }
}

sf::Vector2f Enemy::getPosition() const
{
    if (m_useCircle)
    {
        return m_circleShape.getPosition();
    }
    else
    {
        return m_rectShape.getPosition();
    }
}

void Enemy::setPosition(float x, float y)
{
    m_circleShape.setPosition(x, y);
    m_rectShape.setPosition(x, y);
}

sf::FloatRect Enemy::getBounds() const
{
    if (m_useCircle)
    {
        return m_circleShape.getGlobalBounds();
    }
    else
    {
        return m_rectShape.getGlobalBounds();
    }
}

bool Enemy::isOffScreen() const
{
    sf::FloatRect bounds = getBounds();
    
    // 检查是否超出底部边界
    return bounds.top > m_bottomBound + 50.0f;
}

int Enemy::getHealth() const
{
    return m_health;
}

void Enemy::setHealth(int health)
{
    m_health = health;
}

void Enemy::takeDamage(int damage)
{
    m_health -= damage;
}

bool Enemy::isAlive() const
{
    return m_health > 0;
}

int Enemy::getScore() const
{
    return m_score;
}

Enemy::Type Enemy::getType() const
{
    return m_type;
}

float Enemy::getSpeed() const
{
    return m_speed;
}

bool Enemy::canShoot() const
{
    return m_canShoot && m_shootTimer <= 0.0f;
}

void Enemy::resetShootTimer()
{
    m_shootTimer = m_shootCooldown;
}

float Enemy::getShootCooldown() const
{
    return m_shootCooldown;
}

void Enemy::setGameBounds(float top, float bottom, float left, float right)
{
    m_topBound = top;
    m_bottomBound = bottom;
    m_leftBound = left;
    m_rightBound = right;
}

void Enemy::initShape()
{
    if (m_type == Type::ASTEROID_SMALL || m_type == Type::ASTEROID_MEDIUM || m_type == Type::ASTEROID_LARGE)
    {
        m_useCircle = true;
        
        // 设置圆形形状
        switch (m_type)
        {
            case Type::ASTEROID_SMALL:
                m_circleShape.setRadius(15.0f);
                m_circleShape.setFillColor(sf::Color(100, 100, 100));
                m_circleShape.setOutlineColor(sf::Color(150, 150, 150));
                m_circleShape.setOutlineThickness(2.0f);
                m_circleShape.setOrigin(15.0f, 15.0f);
                break;
                
            case Type::ASTEROID_MEDIUM:
                m_circleShape.setRadius(25.0f);
                m_circleShape.setFillColor(sf::Color(80, 80, 80));
                m_circleShape.setOutlineColor(sf::Color(120, 120, 120));
                m_circleShape.setOutlineThickness(3.0f);
                m_circleShape.setOrigin(25.0f, 25.0f);
                break;
                
            case Type::ASTEROID_LARGE:
                m_circleShape.setRadius(40.0f);
                m_circleShape.setFillColor(sf::Color(60, 60, 60));
                m_circleShape.setOutlineColor(sf::Color(100, 100, 100));
                m_circleShape.setOutlineThickness(4.0f);
                m_circleShape.setOrigin(40.0f, 40.0f);
                break;
                
            default:
                break;
        }
    }
    else
    {
        m_useCircle = false;
        
        // 设置矩形形状
        switch (m_type)
        {
            case Type::DRONE:
                m_rectShape.setSize(sf::Vector2f(35.0f, 35.0f));
                m_rectShape.setFillColor(sf::Color::Red);
                m_rectShape.setOutlineColor(sf::Color::White);
                m_rectShape.setOutlineThickness(2.0f);
                m_rectShape.setOrigin(17.5f, 17.5f);
                break;
                
            case Type::ADVANCED_DRONE:
                m_rectShape.setSize(sf::Vector2f(45.0f, 45.0f));
                m_rectShape.setFillColor(sf::Color::Magenta);
                m_rectShape.setOutlineColor(sf::Color::White);
                m_rectShape.setOutlineThickness(3.0f);
                m_rectShape.setOrigin(22.5f, 22.5f);
                break;
                
            default:
                break;
        }
    }
}

void Enemy::setPropertiesByType()
{
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_real_distribution<float> rotDist(-90.0f, 90.0f);
    
    switch (m_type)
    {
        case Type::ASTEROID_SMALL:
            m_speed = 120.0f;
            m_health = 1;
            m_maxHealth = 1;
            m_score = 10;
            m_rotationSpeed = rotDist(gen);
            m_canShoot = false;
            break;
            
        case Type::ASTEROID_MEDIUM:
            m_speed = 100.0f;
            m_health = 2;
            m_maxHealth = 2;
            m_score = 25;
            m_rotationSpeed = rotDist(gen);
            m_canShoot = false;
            break;
            
        case Type::ASTEROID_LARGE:
            m_speed = 80.0f;
            m_health = 3;
            m_maxHealth = 3;
            m_score = 50;
            m_rotationSpeed = rotDist(gen);
            m_canShoot = false;
            break;
            
        case Type::DRONE:
            m_speed = 150.0f;
            m_health = 2;
            m_maxHealth = 2;
            m_score = 30;
            m_rotationSpeed = 0.0f;
            m_canShoot = true;
            m_shootCooldown = 2.5f;
            break;
            
        case Type::ADVANCED_DRONE:
            m_speed = 130.0f;
            m_health = 4;
            m_maxHealth = 4;
            m_score = 60;
            m_rotationSpeed = 0.0f;
            m_canShoot = true;
            m_shootCooldown = 1.8f;
            break;
    }
}

void Enemy::updateDroneBehavior(sf::Time deltaTime)
{
    float deltaSeconds = deltaTime.asSeconds();
    
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_real_distribution<float> xDist(-1.0f, 1.0f);
    
    float xMove = xDist(gen) * 50.0f;
    
    sf::Vector2f position = getPosition();
    position.x += xMove * deltaSeconds;
    position.y += m_speed * deltaSeconds;
    
    // 边界检查
    if (position.x < m_leftBound + 20.0f)
    {
        position.x = m_leftBound + 20.0f;
    }
    if (position.x > m_rightBound - 20.0f)
    {
        position.x = m_rightBound - 20.0f;
    }
    
    setPosition(position.x, position.y);
}
