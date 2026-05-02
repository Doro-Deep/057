#include "EnemyBullet.h"

EnemyBullet::EnemyBullet(float x, float y, Type type)
    : m_type(type)
    , m_speed(300.0f)
    , m_damage(1)
    , m_direction(0.0f, 1.0f)
    , m_topBound(0.0f)
    , m_bottomBound(0.0f)
{
    setPropertiesByType();
    initShape();
    m_shape.setPosition(x, y);
}

EnemyBullet::~EnemyBullet()
{
}

void EnemyBullet::update(sf::Time deltaTime)
{
    float deltaSeconds = deltaTime.asSeconds();
    m_shape.move(m_direction * m_speed * deltaSeconds);
}

void EnemyBullet::draw(sf::RenderWindow& window)
{
    window.draw(m_shape);
}

sf::Vector2f EnemyBullet::getPosition() const
{
    return m_shape.getPosition();
}

sf::FloatRect EnemyBullet::getBounds() const
{
    return m_shape.getGlobalBounds();
}

bool EnemyBullet::isOffScreen() const
{
    sf::FloatRect bounds = m_shape.getGlobalBounds();
    
    // 向下移动的子弹
    return bounds.top > m_bottomBound + 20.0f;
}

int EnemyBullet::getDamage() const
{
    return m_damage;
}

void EnemyBullet::setDamage(int damage)
{
    m_damage = damage;
}

EnemyBullet::Type EnemyBullet::getType() const
{
    return m_type;
}

void EnemyBullet::setGameBounds(float top, float bottom)
{
    m_topBound = top;
    m_bottomBound = bottom;
}

void EnemyBullet::initShape()
{
    // 根据类型设置不同的形状
    switch (m_type)
    {
        case Type::NORMAL:
            m_shape.setRadius(6.0f);
            m_shape.setFillColor(sf::Color::Red);
            m_shape.setOrigin(6.0f, 6.0f);
            break;
            
        case Type::FAST:
            m_shape.setRadius(4.0f);
            m_shape.setFillColor(sf::Color(255, 100, 100));
            m_shape.setOrigin(4.0f, 4.0f);
            break;
            
        case Type::LARGE:
            m_shape.setRadius(10.0f);
            m_shape.setFillColor(sf::Color(200, 0, 0));
            m_shape.setOutlineColor(sf::Color::White);
            m_shape.setOutlineThickness(1.0f);
            m_shape.setOrigin(10.0f, 10.0f);
            break;
    }
}

void EnemyBullet::setPropertiesByType()
{
    switch (m_type)
    {
        case Type::NORMAL:
            m_speed = 300.0f;
            m_damage = 1;
            break;
        case Type::FAST:
            m_speed = 450.0f;
            m_damage = 1;
            break;
        case Type::LARGE:
            m_speed = 250.0f;
            m_damage = 2;
            break;
    }
}
