#include "PowerUp.h"

PowerUp::PowerUp(float x, float y, Type type)
    : m_type(type)
    , m_value(1)
    , m_speed(100.0f)
    , m_rotationSpeed(90.0f)
    , m_scaleTimer(0.0f)
    , m_scalingUp(true)
    , m_baseScale(1.0f)
    , m_topBound(0.0f)
    , m_bottomBound(0.0f)
{
    setPropertiesByType();
    initShape();
    m_shape.setPosition(x, y);
}

PowerUp::~PowerUp()
{
}

void PowerUp::update(sf::Time deltaTime)
{
    float deltaSeconds = deltaTime.asSeconds();
    
    // 向下移动
    m_shape.move(0.0f, m_speed * deltaSeconds);
    
    // 更新动画
    updateAnimation(deltaTime);
}

void PowerUp::draw(sf::RenderWindow& window)
{
    window.draw(m_shape);
}

sf::Vector2f PowerUp::getPosition() const
{
    return m_shape.getPosition();
}

sf::FloatRect PowerUp::getBounds() const
{
    return m_shape.getGlobalBounds();
}

bool PowerUp::isOffScreen() const
{
    sf::FloatRect bounds = m_shape.getGlobalBounds();
    
    // 检查是否超出底部边界
    return bounds.top > m_bottomBound + 50.0f;
}

PowerUp::Type PowerUp::getType() const
{
    return m_type;
}

int PowerUp::getValue() const
{
    return m_value;
}

void PowerUp::setValue(int value)
{
    m_value = value;
}

void PowerUp::setGameBounds(float top, float bottom)
{
    m_topBound = top;
    m_bottomBound = bottom;
}

void PowerUp::initShape()
{
    // 根据类型设置不同的形状
    switch (m_type)
    {
        case Type::WEAPON_UPGRADE:
            m_shape.setRadius(15.0f);
            m_shape.setFillColor(sf::Color::Yellow);
            m_shape.setOutlineColor(sf::Color::White);
            m_shape.setOutlineThickness(2.0f);
            m_shape.setOrigin(15.0f, 15.0f);
            break;
            
        case Type::HEALTH:
            m_shape.setRadius(15.0f);
            m_shape.setFillColor(sf::Color::Green);
            m_shape.setOutlineColor(sf::Color::White);
            m_shape.setOutlineThickness(2.0f);
            m_shape.setOrigin(15.0f, 15.0f);
            break;
            
        case Type::SCORE_BOOST:
            m_shape.setRadius(12.0f);
            m_shape.setFillColor(sf::Color::Cyan);
            m_shape.setOutlineColor(sf::Color::White);
            m_shape.setOutlineThickness(2.0f);
            m_shape.setOrigin(12.0f, 12.0f);
            break;
            
        case Type::SHIELD:
            m_shape.setRadius(18.0f);
            m_shape.setFillColor(sf::Color::Blue);
            m_shape.setOutlineColor(sf::Color::White);
            m_shape.setOutlineThickness(2.0f);
            m_shape.setOrigin(18.0f, 18.0f);
            break;
    }
}

void PowerUp::setPropertiesByType()
{
    switch (m_type)
    {
        case Type::WEAPON_UPGRADE:
            m_value = 1;
            m_speed = 100.0f;
            m_rotationSpeed = 90.0f;
            break;
        case Type::HEALTH:
            m_value = 1;
            m_speed = 120.0f;
            m_rotationSpeed = 70.0f;
            break;
        case Type::SCORE_BOOST:
            m_value = 50;
            m_speed = 110.0f;
            m_rotationSpeed = 120.0f;
            break;
        case Type::SHIELD:
            m_value = 3;
            m_speed = 90.0f;
            m_rotationSpeed = 60.0f;
            break;
    }
}

void PowerUp::updateAnimation(sf::Time deltaTime)
{
    float deltaSeconds = deltaTime.asSeconds();
    
    // 旋转动画
    m_shape.rotate(m_rotationSpeed * deltaSeconds);
    
    // 缩放动画
    m_scaleTimer += deltaSeconds;
    if (m_scaleTimer >= 0.5f)
    {
        m_scaleTimer = 0.0f;
        m_scalingUp = !m_scalingUp;
    }
    
    float scaleFactor;
    if (m_scalingUp)
    {
        scaleFactor = m_baseScale + (m_scaleTimer * 0.1f);
    }
    else
    {
        scaleFactor = m_baseScale + 0.05f - (m_scaleTimer * 0.1f);
    }
    
    m_shape.setScale(scaleFactor, scaleFactor);
}
