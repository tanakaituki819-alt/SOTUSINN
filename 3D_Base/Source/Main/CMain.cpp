#include "CMain.h"
#include "System/DirectX/CDirectX9.h"
#include "System/DirectX/CDirectX11.h"
#include "Game/CGame.h"

//ウィンドウを画面中央で起動を有効にする.
//#define ENABLE_WINDOWS_CENTERING

//LoadPNGAsIconで使用している
#include <gdiplus.h>
#pragma comment(lib, "gdiplus.lib")
#include <iostream>
#include <System/RawInput/RawInput.h>


//=================================================
//	定数.
//=================================================
const TCHAR WND_TITLE[] = _T( "お先にいただきます！" );
const TCHAR APP_NAME[]	= _T( "お先にいただきます！" );


/********************************************************************************
*	メインクラス.
**/
//=================================================
//	コンストラクタ.
//=================================================
static CDirectX11* pDX11;
CMain::CMain()
	//初期化リスト.
	: m_hWnd	( nullptr )
	, m_pDx9	( nullptr )
	, m_pDx11	( nullptr )
	, m_pGame	( nullptr )
{
	m_pDx9 = new CDirectX9();
	m_pDx11 = new CDirectX11();
	pDX11 = m_pDx11;
	// --- GDI+ の初期化（WinMainなどの最初で1回だけ呼ぶ） ---
	ULONG_PTR gdiplusToken;
	Gdiplus::GdiplusStartupInput gdiplusStartupInput;
	Gdiplus::GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, nullptr);


	// 1 にするとコンソールを表示、0 にすると表示しない
#define USE_CONSOLE 0

	FILE* pFile = nullptr;
#if USE_CONSOLE
	AllocConsole();
	// stdout / stderr を新しく作成したコンソールにリダイレクト
	freopen_s(&pFile, "CONOUT$", "w", stdout);
	freopen_s(&pFile, "CONOUT$", "w", stderr);
	// コンソールの出力文字コードを UTF-8 に変更する
	SetConsoleOutputCP(65001);
#else
	// コンソールなし：出力は捨てる（cout / printf を呼んでも落ちない）
	freopen_s(&pFile, "NUL", "w", stdout);
	freopen_s(&pFile, "NUL", "w", stderr);
#endif
	std::cout.clear();   // 念のためエラー状態を解除
}


//=================================================
//	デストラクタ.
//=================================================
CMain::~CMain()
{
	SAFE_DELETE( m_pGame );
	SAFE_DELETE( m_pDx11 );
	SAFE_DELETE( m_pDx9 );

	DeleteObject( m_hWnd );
}


//更新処理.
void CMain::Update()
{
	//更新処理.
	m_pGame->Update();

	//バックバッファをクリアにする.
	m_pDx11->ClearBackBuffer();

	//描画処理.
	m_pGame->Draw();
	
	//画面に表示.
	m_pDx11->Present();
}


//構築処理.
HRESULT CMain::Create()
{
	//DirectX9構築.
	if( FAILED( m_pDx9->Create( m_hWnd ) ) )
	{
		return E_FAIL;
	}
	//DirectX11構築.
	if( FAILED( m_pDx11->Create( m_hWnd ) ) )
	{
		return E_FAIL;
	}

	//ゲームクラスのインスタンス生成.
	m_pGame = new CGame( *m_pDx9, *m_pDx11, m_hWnd );

	//ゲームクラスの構築（Loadも含める）.
	m_pGame->Create();

	return S_OK;
}

//データロード処理.
HRESULT CMain::LoadData()
{
	//データロード処理.
	m_pGame->LoadData();

	return S_OK;
}


//解放処理.
void CMain::Release()
{
	if( m_pDx11 != nullptr ){
		m_pDx11->Release();
	}
	if( m_pDx9 != nullptr ){
		m_pDx9->Release();
	}
}


//メッセージループ.
void CMain::Loop()
{
	//データロード.
	if( FAILED( LoadData() )){
		return;
	}

	//------------------------------------------------
	//	フレームレート調整準備.
	//------------------------------------------------
	float Rate = 0.0f;	//レート.
	DWORD sync_old = timeGetTime();			//過去時間.
	DWORD sync_now;							//現在時間.
	DWORD i = 0;
	int c = 0;
	//時間処理のため、最小単位を1ミリ秒に変更.
	timeBeginPeriod( 1 );
	Rate = 1000.0f / static_cast<float>(FPS); //理想時間を算出.

	//メッセージループ.
	MSG msg = { 0 };
	ZeroMemory( &msg, sizeof( msg ) );

	while( msg.message != WM_QUIT )
	{
		sync_now = timeGetTime();	//現在の時間を取得.

		if( PeekMessage( &msg, nullptr, 0, 0, PM_REMOVE ) )
		{
			TranslateMessage( &msg );
			DispatchMessage( &msg );
		}
		else if( sync_now - sync_old >= Rate )
		{
			i += sync_now - sync_old;
			sync_old = sync_now;	//現在時間に置き換え.

			//更新処理.
			Update();

			if (i >= 1000)	//1秒経過.
			{


				std::cout << c << std::endl;
				i = 0;	//現在の時間に更新.
				c = 0;
			}
			c++;	//フレーム数UP.

		}

	}
	//アプリケーションの終了.
	Release();
}

//ウィンドウ初期化関数.
HRESULT CMain::InitWindow(
	HINSTANCE hInstance,	//インスタンス.
	INT x, INT y,			//ウィンドウx,y座標.
	INT width, INT height)	//ウィンドウ幅,高さ.
{
	//ウィンドウの定義.
	WNDCLASSEX wc;
	ZeroMemory( &wc, sizeof( wc ) );//初期化(0を設定).

	wc.cbSize = sizeof(wc);
	wc.style = CS_HREDRAW | CS_VREDRAW;
	wc.lpfnWndProc = MsgProc;//WndProc;
	wc.hInstance = hInstance;
	//wc.hIcon = LoadIcon(nullptr, IDI_SHIELD);//下のアイコン
	wc.hIcon = LoadPNGAsIcon(_T("Data\\ICON.png"));
	wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
	wc.hbrBackground = (HBRUSH)GetStockObject(LTGRAY_BRUSH);
	wc.lpszClassName = APP_NAME;
	//wc.hIconSm = LoadIcon(nullptr, IDI_SHIELD);//ウインドウのアイコン
	wc.hIconSm = LoadPNGAsIcon(_T("Data\\ICON.png"));
	//ウィンドウクラスをWindowsに登録.
	if( !RegisterClassEx( &wc ) ) {
		_ASSERT_EXPR( false, _T( "ウィンドウクラスの登録に失敗" ) );
		return E_FAIL;
	}

	//--------------------------------------.
	//	ウィンドウ表示位置の調整.
	//--------------------------------------.
	//この関数内でのみ使用する構造体をここで定義.
	struct RECT_WND
	{
		INT x, y, w, h;
		RECT_WND() : x(), y(), w(), h() {}
	} rectWindow;//ここに変数宣言もする.

#ifdef ENABLE_WINDOWS_CENTERING
	//ディスプレイの幅、高さを取得.
	HWND hDeskWnd = nullptr;
	RECT recDisplay;
	hDeskWnd = GetDesktopWindow();
	GetWindowRect( hDeskWnd, &recDisplay );

	//センタリング.
	rectWindow.x = ( recDisplay.right - width ) / 2;	//表示位置x座標.
	rectWindow.y = ( recDisplay.bottom - height ) / 2;	//表示位置y座標.
#endif//ENABLE_WINDOWS_CENTERING

	//--------------------------------------.
	//	ウィンドウ領域の調整.
	//--------------------------------------.
	RECT	rect;		//矩形構造体.
	DWORD	dwStyle;	//ウィンドウスタイル.
	rect.top = 0;			//上.
	rect.left = 0;			//左.
	rect.right = width;		//右.
	rect.bottom = height;	//下.
	dwStyle = WS_OVERLAPPEDWINDOW;	//ウィンドウ種別.

	if( AdjustWindowRect(
		&rect,			//(in)画面サイズが入った矩形構造体.(out)計算結果.
		dwStyle,		//ウィンドウスタイル.
		FALSE ) == 0 )	//メニューを持つかどうかの指定.
	{
		MessageBox(
			nullptr,
			_T( "ウィンドウ領域の調整に失敗" ),
			_T( "エラーメッセージ" ),
			MB_OK );
		return 0;
	}

	//ウィンドウの幅高さ調節.
	rectWindow.w = rect.right - rect.left;
	rectWindow.h = rect.bottom - rect.top;

	//ウィンドウの作成.
	m_hWnd = CreateWindow(
		APP_NAME,					//アプリ名.
		WND_TITLE,					//ウィンドウタイトル.
		dwStyle,					//ウィンドウ種別(普通).
		rectWindow.x , rectWindow.y,	//表示位置x,y座標.
		rectWindow.w, rectWindow.h,	//ウィンドウ幅,高さ.
		nullptr,					//親ウィンドウハンドル.
		nullptr,					//メニュー設定.
		hInstance,					//インスタンス番号.
		nullptr );					//ウィンドウ作成時に発生するイベントに渡すデータ.
	if( !m_hWnd ) {
		_ASSERT_EXPR( false, _T( "ウィンドウ作成失敗" ) );
		return E_FAIL;
	}

	//ウィンドウの表示.
	ShowWindow( m_hWnd, SW_SHOW );
	UpdateWindow( m_hWnd );

	return S_OK;
}


//ウィンドウ関数（メッセージ毎の処理）.
LRESULT CALLBACK CMain::MsgProc(
	HWND hWnd, UINT uMsg,
	WPARAM wParam, LPARAM lParam )
{
	switch( uMsg ) {
	case WM_DESTROY://ウィンドウが破棄されたとき.
		//アプリケーションの終了をWindowsに通知する.
		PostQuitMessage( 0 );
		break;

	case WM_KEYDOWN://キーボードが押されたとき.
		//キー別の処理.
		switch( static_cast<char>( wParam ) ) {
		case VK_ESCAPE:	//ESCｷｰ.
			pDX11->Mini();
			if( MessageBox( nullptr,
				_T( "ゲームを終了しますか？" ),
				_T( "警告" ), MB_YESNO ) == IDYES )
			{
				//ウィンドウを破棄する.
				DestroyWindow( hWnd );
			}
			break;
		}

		break;

	case WM_INPUT:
		//RawInput::SetInpt((HRAWINPUT)lParam);
		break;

	}
	
	//メインに返す情報.
	return DefWindowProc( hWnd, uMsg, wParam, lParam );
}

HICON CMain::LoadPNGAsIcon(const wchar_t* filePath)
{
	HICON hIcon = nullptr;


	// TCHAR(LPCTSTR) から GDI+ 用のワイド文字列(std::wstring)へ変換
#ifdef UNICODE
	// プロジェクトがUnicode設定ならそのまま使える
	std::wstring wPath = filePath;
#else
	// プロジェクトがマルチバイト設定なら、ワイド文字列に変換する
	std::wstring wPath;
	int len = MultiByteToWideChar(CP_ACP, 0, filePath, -1, nullptr, 0);
	if (len > 0) {
		wPath.resize(len - 1);
		MultiByteToWideChar(CP_ACP, 0, filePath, -1, &wPath[0], len);
	}
#endif

	wPath = _T("Data\\ICON.png");
	// 1. PNG画像を読み込む
	Gdiplus::Bitmap* bitmap = Gdiplus::Bitmap::FromFile(wPath.c_str());
	if (bitmap && bitmap->GetLastStatus() == Gdiplus::Ok) {
		// 2. BitmapからHICON（アイコンハンドル）を作成
		bitmap->GetHICON(&hIcon);
		delete bitmap; // メモリ解放
	}

	return hIcon;
}
