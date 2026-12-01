#pragma once
#include "BoardData.h"

class GameManager
{
public:
	GameManager();	// コンストラクタ
	void Update(char b[]);	// 更新
	void Draw() const;	// 描画
	bool SuccessInit() const;	// 初期化の結果を返す
	int GetBoardPosition() const;	// 盤面上の位置を返す

private:
	void Initialize();	// 初期化
	bool MakeBoardGraphHandle();	// 盤面のグラフィックハンドルを作成する
	bool MakePieceGraphHandle();	// コマのグラフィックハンドルを作成する

	const unsigned int BOARD_BACKGROUND_COLOR;	// 盤面の背景色
	const unsigned int BOARD_LINE_COLOR;	// 盤面の線の色
	const unsigned int BOARD_FIRST_PIECE_COLOR;	// 先手のコマの色
	const unsigned int BOARD_SECOND_PIECE_COLOR;	// 後手のコマの色

	bool successInit;	// 初期化の結果
	char board[BOARD_SIZE * BOARD_SIZE + 1];	// 盤面の状態
	int boardHandle;	// 盤面のグラフィックハンドル
	int pieceHandle[2];	// コマのグラフィックハンドル
	int cursorX, cursorY;	// カーソル位置
};