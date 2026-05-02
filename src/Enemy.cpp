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
            
        case Type::SCOUT:
            updateScoutBehavior(deltaTime);
            break;
            
        case Type::HEAVY:
            updateHeavyBehavior(deltaTime);
            break;
            
        case Type::SUICIDE:
            updateSuicideBehavior(deltaTime);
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
    else if (m_type == Type::SCOUT)
    {
        // 快速侦察机：使用小圆形，快速移动
        m_useCircle = true;
        m_circleShape.setRadius(12.0f);
        m_circleShape.setFillColor(sf::Color(255, 165, 0)); // 橙色
        m_circleShape.setOutlineColor(sf::Color::Yellow);
        m_circleShape.setOutlineThickness(2.0f);
        m_circleShape.setOrigin(12.0f, 12.0f);
    }
    else if (m_type == Type::SUICIDE)
    {
        // 自爆机：使用红色圆形，会闪烁
        m_useCircle = true;
        m_circleShape.setRadius(18.0f);
        m_circleShape.setFillColor(sf::Color(255, 50, 50)); // 亮红色
        m_circleShape.setOutlineColor(sf::Color::White);
        m_circleShape.setOutlineThickness(3.0f);
        m_circleShape.setOrigin(18.0f, 18.0f);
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
                
            case Type::HEAVY:
                // 重型装甲机：大矩形，高生命值
                m_rectShape.setSize(sf::Vector2f(60.0f, 50.0f));
                m_rectShape.setFillColor(sf::Color(100, 100, 150)); // 深蓝灰色
                m_rectShape.setOutlineColor(sf::Color(200, 200, 255));
                m_rectShape.setOutlineThickness(4.0f);
                m_rectShape.setOrigin(30.0f, 25.0f);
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
            
        case Type::SCOUT:
            // 快速侦察机：速度快，血量少，不射击但难以躲避
            m_speed = 280.0f;
            m_health = 1;
            m_maxHealth = 1;
            m_score = 20;
            m_rotationSpeed = 180.0f; // 快速旋转
            m_canShoot = false;
            break;
            
        case Type::HEAVY:
            // 重型装甲机：速度慢，血量多，频繁射击
            m_speed = 60.0f;
            m_health = 8;
            m_maxHealth = 8;
            m_score = 100;
            m_rotationSpeed = 0.0f;
            m_canShoot = true;
            m_shootCooldown = 1.2f; // 快速射击
            break;
            
        case Type::SUICIDE:
            // 自爆机：追踪玩家，速度中等，碰撞后造成大伤害
            m_speed = 180.0f;
            m_health = 2;
            m_maxHealth = 2;
            m_score = 40;
            m_rotationSpeed = 0.0f;
            m_canShoot = false;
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

void Enemy::updateScoutBehavior(sf::Time deltaTime)
{
    float deltaSeconds = deltaTime.asSeconds();
    
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_real_distribution<float> xDist(-1.0f, 1.0f);
    
    // 快速侦察机：快速Z字形移动
    sf::Vector2f position = getPosition();
    
    // 快速向下移动
    position.y += m_speed * deltaSeconds;
    
    // 快速左右摆动
    static float zigzagTimer = 0.0f;
    zigzagTimer += deltaSeconds;
    float zigzag = std::sin(zigzagTimer * 8.0f) * 150.0f;
    
    position.x += zigzag * deltaSeconds;
    
    // 旋转
    if (m_useCircle)
    {
        m_circleShape.rotate(m_rotationSpeed * deltaSeconds);
    }
    
    // 边界检查
    if (position.x < m_leftBound + 15.0f)
    {
        position.x = m_leftBound + 15.0f;
    }
    if (position.x > m_rightBound - 15.0f)
    {
        position.x = m_rightBound - 15.0f;
    }
    
    setPosition(position.x, position.y);
}

void Enemy::updateHeavyBehavior(sf::Time deltaTime)
{
    float deltaSeconds = deltaTime.asSeconds();
    
    // 重型装甲机：缓慢向下移动，稳定射击
    sf::Vector2f position = getPosition();
    
    // 缓慢向下移动
    position.y += m_speed * deltaSeconds;
    
    // 轻微左右摆动
    static float swayTimer = 0.0f;
    swayTimer += deltaSeconds;
    float sway = std::sin(swayTimer * 2.0f) * 30.0f;
    
    position.x += sway * deltaSeconds;
    
    // 边界检查
    if (position.x < m_leftBound + 35.0f)
    {
        position.x = m_leftBound + 35.0f;
    }
    if (position.x > m_rightBound - 35.0f)
    {
        position.x = m_rightBound - 35.0f;
    }
    
    setPosition(position.x, position.y);
}

void Enemy::updateSuicideBehavior(sf::Time deltaTime)
{
    float deltaSeconds = deltaTime.asSeconds();
    
    // 自爆机：追踪玩家
    sf::Vector2f position = getPosition();
    
    // 如果有目标位置，向目标移动
    sf::Vector2f direction = m_targetPosition - position;
    float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
    
    if (length > 0.0f)
    {
        direction.x /= length;
        direction.y /= length;
        
        // 主要向下移动，但也会向玩家方向偏移
        position.x += direction.x * m_speed * 0.6f * deltaSeconds;
        position.y += m_speed * deltaSeconds;
    }
    else
    {
        // 如果没有目标，直接向下移动
        position.y += m_speed * deltaSeconds;
    }
    
    // 闪烁效果（表示即将爆炸）
    static float blinkTimer = 0.0f;
    blinkTimer += deltaSeconds;
    if (m_useCircle)
    {
        // 根据位置改变颜色，越接近底部越红
        float ratio = position.y / m_bottomBound;
        sf::Uint8 red = static_cast<sf::Uint8>(255);
        sf::Uint8 green = static_cast<sf::Uint8>(50 * (1.0f - ratio));
        sf::Uint8 blue = static_cast<sf::Uint8>(50 * (1.0f - ratio));
        m_circleShape.setFillColor(sf::Color(red, green, blue));
        
        // 闪烁
        if (blinkTimer > 0.15f)
        {
            blinkTimer = 0.0f;
            sf::Color currentColor = m_circleShape.getFillColor();
            if (currentColor.a == 255)
            {
                m_circleShape.setFillColor(sf::Color(currentColor.r, currentColor.g, currentColor.b, 150));
            }
            else
            {
                m_circleShape.setFillColor(sf::Color(currentColor.r, currentColor.g, currentColor.b, 255));
            }
        }
    }
    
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
