#pragma once
#include "VideoControlInterface.h"
#include <IEffectVideo.h>


extern "C" {
#include <libswscale/swscale.h>
}
#include <ParamInit.h>
#include "WindowMain.h"
#include "EffectVideoParameter.h"
#include "VideoInterface.h"
#include "RenderVideoOpenGL.h"
#include <wx/glcanvas.h>
#include <IBitmapRenderInterface.h>
#include <VideoStabilization.h>

using namespace Regards::Window;
using namespace Regards::Picture;
using namespace Regards::Video;
using namespace Regards::OpenCV;
using namespace Regards::OpenGL;
class CFFmfc;
class CDataAVFrame;
class Chqdn3d;

namespace Regards
{
	namespace Video
	{
		class CThumbnailVideo;
	}
}

class CVideoControlSoft : public IBitmapRenderInterface, public CVideoControlInterface
{
public:
	CVideoControlSoft(CWindowMain* windowMain, wxWindow * window, IVideoInterface* eventPlayer);
	~CVideoControlSoft() override;

	wxWindow * GetMainWindow();
	void SetParent(wxWindow* parent) override;
	void ReloadResource();
	bool IsPause();
	void SetCurrentclock(wxString message);

	int GetVolume();
	void SetVolume(const int& pos);
	void ChangeVideoFormat();

	void QuitMovie();
	int GetZoomIndex();
	void SetZoomIndex(const int& pos);
	void ShrinkVideo();
	void RepeatVideo();
	void DiaporamaMode(const bool& value);
	vector<int> GetZoomValue();
	virtual cv::Mat SavePicture(bool& isFromBuffer);
	bool IsAvailable();
	void VideoStart(wxCommandEvent& event);
	void SetVideoPreviewEffect(CEffectParameter* effectParameter);
	void UpdateFiltre(CEffectParameter* effectParameter);
	CEffectParameter* GetParameter();
	void OnPlay();
	void OnStop(wxString photoName);
	void OnPause();
	int PlayMovie(const wxString& movie, const bool& play);
	int ChangeAudioStream(int newStreamAudio);
	int ChangeSubtitleStream(int newStreamSubtitle);
	int getWidth();
	int getHeight();

	bool GetPausedValue();
	void RedrawFrame();
	void UpdateScreenRatio() override;

	void Rotate90();
	void Rotate270();
	void FlipVertical();
	void FlipHorizontal();
	void PlayFirstMovie(const bool& firstMovie);

	void OnIdle(wxIdleEvent& evt) override;
	void OnPaint3D(wxGLCanvas* canvas, CRenderOpenGL* renderOpenGL) override;
	void OnPaint2D(wxWindow* gdi) override;
	void OnMouseMove(wxMouseEvent& event) override;
	void OnLButtonDown(wxMouseEvent& event) override;
	void OnRButtonDown(wxMouseEvent& event) override;
	void OnLButtonUp(wxMouseEvent& event) override;

	void OnLDoubleClick(wxMouseEvent& event) override
	{
	};

	void OnMouseWheel(wxMouseEvent& event) override
	{
	};
	void OnKeyDown(wxKeyEvent& event) override;
	void OnKeyUp(wxKeyEvent& event) override;

	void OnTimer(wxTimerEvent& event) override;
	void OnCommand(wxCommandEvent& event) override;
	vector<int> GetListTimer() override;
	vector<int> GetListCommand() override;
	void SetEndProgram(const bool& endProgram) override;
	int UpdateResized() override;
    
    wxString GetAcceleratorHardware();
	bool ApplyVideoEffect() override;

protected:
	void OnSetPosition(wxCommandEvent& event);
	void OnLeftPosition(wxCommandEvent& event);
	void OnTopPosition(wxCommandEvent& event);
	void EndVideoThread(wxCommandEvent& event);
	void VideoRotation(wxCommandEvent& event);
	void OnScrollMove(wxCommandEvent& event);
	void OnPauseMovie(wxCommandEvent& event);
	void OnVideoDuration(wxCommandEvent& event);
	void OnShowFPS(wxTimerEvent& event);
	void OnPlayStart(wxTimerEvent& event);
	void OnPlayStop(wxTimerEvent& event);
	void OnSetPos(wxCommandEvent& event);
	void OnSetData(wxCommandEvent& event);
	void OnSetSubtitle(wxCommandEvent& event);
	void OnSetSubtitleImage(wxCommandEvent& event);
	void OnDeleteSubtitulePicture(wxCommandEvent& event);
    void ErrorDecodingFrame();
	void OnSetFramePos(wxCommandEvent& event);
	void OnUpdateFiltreEffect(wxCommandEvent& event);
	void CalculPositionPicture(const float& x, const float& y);
	
	int IsSupportOpenCL();
	int IsSupportCuda();
	bool ApplyOpenCVEffect(cv::Mat& image);
	bool IsHardwareCompatible();
	float GetHauteurMax();
	float GetLargeurMax();
	void CalculTextureSize(int& widthOut, int& heightOut);
	void UpdateScrollBar();
	void MoveTop();
	void MoveLeft();
	void MoveBottom();
	void MoveRight();


	bool GetProcessEnd() override;

	void Resize() override;
	void calculate_display_rect(wxRect* rect, int scr_xleft, int scr_ytop, int scr_width, int scr_height);
	void RenderToTexture();


	void ZoomOn();
	void ZoomOut();
	void CalculCenterPicture();
	bool IsCPUContext();


	int GetBitmapWidth();
	int GetBitmapHeight();
	void MouseClick(const int& xPos, const int& yPos);
	void MouseRelease(const int& xPos, const int& yPos);

	void TestMaxX();
	void TestMaxY();
	void RenderFFmpegToTexture();

	void StopVideoThread(wxCommandEvent& event);
	float CalculRatio(const int& pictureWidth, const int& pictureHeight);
	void SetSoundVolume(const int& soundVolume);
	int GetSoundVolume();
	float GetZoomRatio();
	void CalculRectPictureInterpolation(wxRect& rc, int& widthInterpolationSize, int& heightInterpolationSize,
	                                    int& left, int& top, const bool& invertY, const bool& invertX);
	void CalculPositionVideo(int& widthOutput, int& heightOutput, wxRect& rc);

	int GetSrcBitmapWidth();
	int GetSrcBitmapHeight();
	float GetMovieRatio();

#ifdef _DEBUG

	void DebugRenderTime(
		const std::chrono::high_resolution_clock::time_point& start,
		const char* name);
#endif
	

    int Play(const wxString& movie);
	// ---------------------------------------------------------------------
	// Helpers internes (refactorisation, aucune API publique modifiée)
	// ---------------------------------------------------------------------
	double GetScaleFactor() const;
	void NotifyPreviewWindow(wxEventType eventType);
	void PostMoveToParent(wxEventType eventType);
	void PersistOrientation();
	void RotateBy(int degrees);
	wxString GetConfiguredHardwareDecoder() const;
	float GetAdjustedSrcWidth();
	void GetInterpolationParameters(int& filterInterpolation, int& widthOutput, int& heightOutput, wxRect& rc);
	void StopFpsTimer();

	// Étapes de OnPaint3D
	void ConvertFrameForOpenCL(bool useOpenCL, bool hasAVFrame, bool applyEffects);
	void UploadVideoTexture(bool useOpenCL, bool hasAVFrame, bool applyEffects, CRegardsConfigParam* regardsParam);
	void DrawVideoFrame(CRenderOpenGL* renderOpenGL, double scaleFactor, int widthOutput, int heightOutput, wxRect& rc);
	void DrawSubtitles(CRenderOpenGL* renderOpenGL, double scaleFactor);
	void ScheduleVideoStart();

	wxFloatRect floatRect;


	CPictureArray pictureArray;
	int mouseScrollX = 0;
	int mouseScrollY = 0;
	bool mouseBlock = false;
	float centerX = 0;
	float centerY = 0;
	bool subtilteUpdate = false;
	int old_width = 0;
	int old_height = 0;
	bool pause = false;
	wxString filename;
	bool reinititTexture = false;
	bool newVideo = true;
	bool videoEnd = true;
	bool stopVideo = false;
	bool isDiaporama = false;
	bool exit = false;
	bool quitWindow = false;
	bool videoStart = false;
	wxString msgFrame = "";
	CWindowMain* windowMain = nullptr;

	bool initStart = false;
	bool videoRenderStart = false;
	wxString standByMovie;

	wxCursor hCursorHand;
    
    bool isHardwareDecoder = true;

	bool videoRender = false;;
	bool videoStartRender = false;

    
    
	cv::Mat matScreen;
	std::atomic<float> video_aspect_ratio{ 0.0f };
	std::atomic<int> widthVideo{ 0 };
	std::atomic<int> heightVideo{ 0 };
    std::atomic<float> ratioVideo{1.0f};
	std::atomic<bool> isAvailable{ true };
	int angle = 0;
    
	bool flipV = false;
	bool flipH = false;
	bool oldBicubic = false;
	bool repeatVideo = false;
	int isCPU = -1;


	int nbFrame = 0;
	wxString message;
	cv::Mat pictureSubtitle;
	
	//cv::Mat pictureVideo;
	int64_t videoPosition = 0;
	int64_t oldvideoPosition = 0;
	bool updateContext = true;
	bool controlKeyPush = false;
	
	int posLargeur = 0;
	int posHauteur = 0;
	bool shrinkVideo = false;
	int oldWidth = 0;
	int oldHeight = 0;
	bool startVideo = false;
	bool processVideoEnd = false;
	bool openGLDecoding = true;
	wxString acceleratorHardware = "";
	bool isOpenGLDecoding = false;
	float startingTime = 0;

	int oldLevelDenoise = 4;
	int oldwidthDenoise = 0;
	int oldheightDenoise = 0;
	bool isInit = false;
	bool firstMovie = true;
	
	
    std::atomic<bool> needToRefresh{ false };

	bool inverted = true;

	
	cv::Mat render;
	wxWindow* parentRender = nullptr;
	bool endProgram = false;
	wxString colorRange = "";
	wxString colorSpace = "";
	uint8_t* src = nullptr;
	int sizesrc = 0;
    
    bool startVideoAfterProblem = false;

	wxString subtitleText = "";
	int typeSubtitle = 0;

	int widthContext = 0;
	int heightContext = 0;
	bool errorDecoding = false;
	bool isHardwareDecoding = false;

	int autoconstrast = 0;
	int applyStabilization = 0;
	int filmEnhance = 0;
	int filmcolorisation = 0;


	IVideoInterface* eventPlayer = nullptr;
	CRegardsConfigParam* config = nullptr;
	
	
	CRenderOpenGL* renderOpenGL = nullptr;
	wxWindow* window = nullptr;
	CVideoEffectParameter videoEffectParameter;

	std::unique_ptr<IEffectVideo> openclEffectYUV = nullptr;
	std::unique_ptr<CRenderVideoOpenGL> renderBitmapOpenGL;
	std::unique_ptr<CDataAVFrame> pictureFrame = nullptr;
	std::unique_ptr<Regards::OpenCV::COpenCVStabilization> openCVStabilization;
	std::unique_ptr<Chqdn3d> hq3d = nullptr;
	std::unique_ptr<wxTimer> fpsTimer;
	std::unique_ptr<wxTimer> playStartTimer;
	std::unique_ptr<wxTimer> assSubtitleTimer;
	std::unique_ptr<CFFmfc> ffmfc;
	std::unique_ptr<wxTimer> playStopTimer;
};
