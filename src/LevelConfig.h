#ifndef LEVEL_CONFIG_H
#define LEVEL_CONFIG_H

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <map>

// 敌人权重配置
struct EnemyWeight
{
    int type;       // 敌人类型索引
    int weight;     // 权重值，越高越容易出现
};

// 单个关卡配置
struct LevelData
{
    int levelNumber;                    // 关卡编号
    std::string levelName;              // 关卡名称
    int enemiesToBoss;                  // 击败多少敌人后进入Boss战
    float enemySpawnInterval;           // 敌人生成间隔（秒）
    float powerUpSpawnInterval;         // 能量核心生成间隔（秒）
    float bossMultiplier;               // Boss属性倍率
    
    // 敌人生成权重配置
    std::vector<EnemyWeight> enemyWeights;
    
    // Boss配置
    int bossHealth;                     // Boss基础生命值
    float bossSpeed;                    // Boss移动速度
    float bossShootCooldown;            // Boss射击间隔
    
    LevelData()
        : levelNumber(1)
        , levelName("First Contact")
        , enemiesToBoss(20)
        , enemySpawnInterval(1.5f)
        , powerUpSpawnInterval(8.0f)
        , bossMultiplier(1.0f)
        , bossHealth(100)
        , bossSpeed(80.0f)
        , bossShootCooldown(1.5f)
    {}
};

// 关卡配置管理器
class LevelConfig
{
public:
    // 敌人类型枚举（与Enemy::Type对应）
    enum EnemyTypeIndex
    {
        ASTEROID_SMALL = 0,
        ASTEROID_MEDIUM = 1,
        ASTEROID_LARGE = 2,
        DRONE = 3,
        ADVANCED_DRONE = 4,
        SCOUT = 5,      // 快速侦察机
        HEAVY = 6,      // 重型装甲机
        SUICIDE = 7     // 自爆机
    };
    
    LevelConfig();
    ~LevelConfig() = default;
    
    // 从内置数组加载默认关卡配置
    void loadDefaultLevels();
    
    // 获取关卡数量
    int getLevelCount() const { return static_cast<int>(m_levels.size()); }
    
    // 获取指定关卡的数据
    const LevelData& getLevel(int levelNumber) const;
    
    // 检查是否有下一关
    bool hasNextLevel(int currentLevel) const
    {
        return currentLevel < getLevelCount();
    }
    
    // 根据权重随机选择敌人类型
    int selectEnemyType(int levelNumber) const;
    
    // 添加自定义关卡
    void addLevel(const LevelData& levelData);
    
    // 清除所有关卡
    void clearLevels() { m_levels.clear(); }
    
private:
    std::map<int, LevelData> m_levels;  // 关卡编号 -> 关卡数据
    LevelData m_defaultLevel;            // 默认关卡（用于找不到指定关卡时）
    
    // 根据权重列表计算总权重
    int calculateTotalWeight(const std::vector<EnemyWeight>& weights) const;
};

#endif // LEVEL_CONFIG_H
