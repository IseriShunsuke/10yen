#pragma once

enum class SceneType
{
    None,
    Title,
    Game,
    GameOver,
    GameClear,
};


class IScene
{
public:
    virtual ~IScene() = default;

    virtual void Initialize() = 0;
    virtual void Update() = 0;
    virtual void Draw() = 0;

    virtual SceneType GetNextScene() = 0;
};

