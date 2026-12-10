#include "SceneManeger.h"

#include "TitleScene.h"
#include "GameScene.h"
#include "GameOver.h"
#include "GameClear.h"

void SceneManager::Initialize()
{
    ChangeScene(SceneType::Title);
}

void SceneManager::ChangeScene(SceneType sceneType)
{
    switch (sceneType)
    {
    case SceneType::Title:
        currentScene_ = std::make_unique<TitleScene>();
        break;

    case SceneType::Game:
        currentScene_ = std::make_unique<GameScene>();
        break;

    case SceneType::GameOver:
        currentScene_ = std::make_unique<GameOver>();
        break;

    case SceneType::GameClear:
        currentScene_ = std::make_unique<GameClear>();
        break;

    default:
        return;
    }

    currentScene_->Initialize();
}

void SceneManager::Update()
{
    if (!currentScene_)
    {
        return;
    }

    // 現在のシーンを更新
    currentScene_->Update();

    // 次のシーンを取得
    SceneType nextScene = currentScene_->GetNextScene();

    // シーン切り替え
    if (nextScene != SceneType::None)
    {
        ChangeScene(nextScene);
    }
}

void SceneManager::Draw()
{
    if (currentScene_)
    {
        currentScene_->Draw();
    }
}