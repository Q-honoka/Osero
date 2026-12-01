#include "GameManager.h"
#include "WindowData.h"
#include "BoardData.h"
#include "DxLib.h"

constexpr int BOARD_WIDTH = WINDOW_WIDTH / 4 * 3;	// 盤面の幅
constexpr int BOARD_HEIGHT = BOARD_WIDTH;	// 盤面の高さ
constexpr int BOARD_PIECE_SIZE = (BOARD_WIDTH / BOARD_SIZE) / 4 * 3;	// 盤面のマスの幅

/// <summary>
/// コンストラクタ
/// </summary>
GameManager::GameManager() :
	BOARD_BACKGROUND_COLOR(GetColor(0, 180, 0)),
	BOARD_LINE_COLOR(GetColor(0, 0, 0)),
	BOARD_FIRST_PIECE_COLOR(GetColor(0, 0, 0)),
	BOARD_SECOND_PIECE_COLOR(GetColor(255, 255, 255)),
	successInit(false),
	boardHandle(-1)
{
	Initialize();
}

/// <summary>
/// 更新
/// </summary>
/// <param name="b">最新の盤面</param>
void GameManager::Update(char b[])
{
	memcpy(board, b, BOARD_SIZE * BOARD_SIZE + 1);
	board[BOARD_SIZE * BOARD_SIZE] = '\0';
	GetMousePoint(&cursorX, &cursorY);
}

/// <summary>
/// 描画
/// </summary>
void GameManager::Draw() const
{
	ClearDrawScreen();

	DrawGraph(0, 0, boardHandle, TRUE);

	// コマの描画
	int spaceSize = BOARD_WIDTH / BOARD_SIZE;
	for (int i = 0; i < BOARD_SIZE; i++)
	{
		for (int j = 0; j < BOARD_SIZE; j++)
		{
			char current = board[BOARD_SIZE * i + j];
			if (current == static_cast<char>(BOARD_STATE::BLANK))
				continue;

			int x = spaceSize * j + spaceSize / 2;
			int y = spaceSize * i + spaceSize / 2;
			int hdl = -1;
			// 先手のコマを設置
			if (current == static_cast<char>(BOARD_STATE::FIRST))
			{
				hdl = pieceHandle[0];
			}
			// 後手のコマを配置
			if (current == static_cast<char>(BOARD_STATE::SECOND))
			{
				hdl = pieceHandle[1];
			}
			// 中心座標を使って描画する
			DrawRotaGraph(x, y, 1, 0, hdl, TRUE, FALSE);
		}
	}

	ScreenFlip();
}

/// <summary>
/// 初期化の結果を返す
/// </summary>
/// <returns>成功した場合 true を返す</returns>
bool GameManager::SuccessInit() const
{
	return successInit;
}

/// <summary>
/// 盤面上の位置を返す
/// </summary>
/// <returns>
/// -1:盤面の外
/// それ以外：盤面の中
/// </returns>
int GameManager::GetBoardPosition() const
{
	int x = -1, y = -1;

	// Xの位置を調べる
	for (int i = 0; i <= BOARD_SIZE; i++)
	{
		// カーソルが現在マスの右端より左なら、X座標のマス番号は index - 1
		if (cursorX < i * (BOARD_WIDTH / BOARD_SIZE))
		{
			x = i - 1;
			break;
		}
	}

	// Yの位置を調べる
	for (int i = 0; i <= BOARD_SIZE; i++)
	{
		// カーソルが現在マスの下端より上なら、Y座標のマス番号は index - 1
		if (cursorY < i * (BOARD_HEIGHT / BOARD_SIZE))
		{
			y = i - 1;
			break;
		}
	}

	// XとYのマス番号が見つかった場合は、カーソルのあるマス番号を返す
	if (x != -1 && y != -1)
	{
		return y * BOARD_SIZE + x;
	}

	return -1;
}

/// <summary>
/// 初期化
/// </summary>
void GameManager::Initialize()
{
	successInit = MakeBoardGraphHandle() && MakePieceGraphHandle();
}

/// <summary>
/// 盤面のグラフィックハンドルを作成する
/// </summary>
/// <returns>作成できた場合 true を返す</returns>
bool GameManager::MakeBoardGraphHandle()
{
	// 盤面の描画
	DrawBox(0, 0, BOARD_WIDTH, BOARD_HEIGHT, BOARD_BACKGROUND_COLOR, TRUE);
	// 盤面のマス目の描画
	for (int i = 0; i < BOARD_SIZE; ++i)
	{
		DrawLine(0, BOARD_HEIGHT / BOARD_SIZE * i, BOARD_WIDTH, BOARD_HEIGHT / BOARD_SIZE * i, BOARD_LINE_COLOR);
		DrawLine(BOARD_WIDTH / BOARD_SIZE * i, 0, BOARD_WIDTH / BOARD_SIZE * i, BOARD_HEIGHT, BOARD_LINE_COLOR);
	}

	boardHandle = MakeGraph(BOARD_WIDTH, BOARD_HEIGHT);
	if (boardHandle == -1) return false;

	GetDrawScreenGraph(0, 0, BOARD_WIDTH, BOARD_HEIGHT, boardHandle);
	return true;
}

/// <summary>
/// コマのグラフィックハンドルを作成する
/// </summary>
/// <returns>作成できた場合 true を返す</returns>
bool GameManager::MakePieceGraphHandle()
{
	// 先手のコマの描画
	ClearDrawScreen();
	DrawCircle(BOARD_PIECE_SIZE / 2, BOARD_PIECE_SIZE / 2, BOARD_PIECE_SIZE / 2, BOARD_FIRST_PIECE_COLOR, TRUE);
	pieceHandle[0] = MakeGraph(BOARD_PIECE_SIZE, BOARD_PIECE_SIZE);
	GetDrawScreenGraph(0, 0, BOARD_PIECE_SIZE, BOARD_PIECE_SIZE, pieceHandle[0]);

	// 後手のコマの描画
	ClearDrawScreen();
	DrawCircle(BOARD_PIECE_SIZE / 2, BOARD_PIECE_SIZE / 2, BOARD_PIECE_SIZE / 2, BOARD_SECOND_PIECE_COLOR, TRUE);
	pieceHandle[1] = MakeGraph(BOARD_PIECE_SIZE, BOARD_PIECE_SIZE);
	GetDrawScreenGraph(0, 0, BOARD_PIECE_SIZE, BOARD_PIECE_SIZE, pieceHandle[1]);

	if (pieceHandle[0] == -1 || pieceHandle[1] == -1) return false;
	return true;
}