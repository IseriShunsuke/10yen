#pragma once
#include "IScene.h"
#include <memory>

class SceneManager
{
public:
	void Initialize();
	void Update();
	void Draw();

private:
	void ChangeScene(SceneType sceneType);

	std::unique_ptr<IScene> currentScene_;

#pragma region 後学&メモ
	/* std::unique_ptr は、ポインタが指しているオブジェクトのメモリ管理を自動で行ってくれる仕組み */
	   /*  - <memory>：スマートポインタを使うためのヘッダー*/
	   /*  - std::unique_ptr：メモリを自動管理するポインタ*/
	   /* - std::make_unique：オブジェクトを生成する関数*/
	   /* - reset()：所有しているオブジェクトを破棄する関数*/


	/*std::unique_ptr<IScene> currentScene_; は、*/

	/*「IScene を継承したシーンを1つ管理する、自動メモリ管理付きのポインタ」*/
#pragma endregion
};

