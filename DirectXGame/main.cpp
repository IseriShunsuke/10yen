#include "KamataEngine.h"
#include <Windows.h>
using namespace KamataEngine;
#include "SceneManeger.h"
#include "TitleScene.h"
#include "GameOver.h"
#include "GameClear.h"
#include "GameScene.h"

// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) {
	KamataEngine::Initialize(L"LE3C_05_イセリ_シュンスケ_10円ゲーム");
	// sorry
	DirectXCommon* dxcommon = DirectXCommon::GetInstance();

	SceneManager sceneManager;
	sceneManager.Initialize();


	// メインループ
	while (true) {
		if (KamataEngine::Update()) {
			break;
		}

		sceneManager.Update();
		

		// 描画開始
		dxcommon->PreDraw();
		Model::PreDraw();

		

		sceneManager.Draw();



		Model::PostDraw();
		// 描画終了
		dxcommon->PostDraw();
	}

	
	sceneManager = SceneManager();
	
	// エンジン終了
	KamataEngine::Finalize();
	return 0;
}
