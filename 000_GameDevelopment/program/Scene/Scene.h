#pragma once
#include "DxLib.h"
#include <map>
#include <fstream>

// --- 列挙型定義 ---
enum class SceneName { Title, Select, Ocean, Result };
enum class EnemyType { Large, Medium, Small };
enum class DebrisType { Large, Medium, Small };

// --- セーブデータ管理クラス ---
class CollectionManager {
public:
    std::map<EnemyType, int> counts;
    int lastScore = 0;    // 今回のスコア
    int highScore = 0;    // 今までの最高スコア

    CollectionManager() {
        counts[EnemyType::Large] = 0;
        counts[EnemyType::Medium] = 0;
        counts[EnemyType::Small] = 0;
        Load(); // 起動時に前回の記録を読み込む
    }

    void Add(EnemyType type) {
        counts[type]++;
        Save();
    }

    void UpdateScore(int newScore) {
        lastScore = newScore;
        if (newScore > highScore) {
            highScore = newScore;
            Save(); // ハイスコア更新時にファイル保存
        }
    }

    // --- セーブ機能 ---
    void Save() {
        std::ofstream ofs("save.dat", std::ios::binary);
        if (!ofs) return;

        ofs.write(reinterpret_cast<const char*>(&highScore), sizeof(highScore));
        for (auto const& [type, count] : counts) {
            ofs.write(reinterpret_cast<const char*>(&count), sizeof(count));
        }
    }

    // --- ロード機能 ---
    void Load() {
        std::ifstream ifs("save.dat", std::ios::binary);
        if (!ifs) return;

        ifs.read(reinterpret_cast<char*>(&highScore), sizeof(highScore));
        for (auto& [type, count] : counts) {
            ifs.read(reinterpret_cast<char*>(&count), sizeof(count));
        }
    }
};

// --- シーン基底クラス ---
class Scene {
public:
    virtual ~Scene() = default;

    // 元のスペル (Initilize) を維持しています
    virtual SceneName Initilize() = 0;
    virtual SceneName Update() = 0;
};