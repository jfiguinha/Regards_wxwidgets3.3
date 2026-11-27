#pragma once
#include "PictureArray.h"

// Optionnel : s'assurer que les en-têtes FFmpeg sont inclus s'ils ne le sont pas via PictureArray.h
extern "C" {
#include <libavutil/frame.h>
}

class CDataAVFrame
{
public:
	CDataAVFrame() = default;

	// L'objet possède un AVFrame* : copie interdite (double av_frame_free).
	CDataAVFrame(const CDataAVFrame&) = delete;
	CDataAVFrame& operator=(const CDataAVFrame&) = delete;

	virtual ~CDataAVFrame()
	{
		// Libération automatique du compteur de référence de la matrice OpenCV
		matFrame.release();

		// Libération conforme à l'API FFmpeg 7.x (gère le nettoyage interne complet)
		if (dst != nullptr)
		{
			av_frame_free(&dst);
		}
	}

	float sample_aspect_ratio = 0.0;
	cv::Mat matFrame;
	int width = 0;
	int height = 0;
	bool isHardwareDecoding = false;
	float ratioVideo = 1.0f;
	AVFrame* dst = nullptr;
};