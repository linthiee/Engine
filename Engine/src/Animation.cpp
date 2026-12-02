#include "Animation.h"

Animation::Animation() :
	_previousFrame(0),
	_currentFrame(0),
	_currentTime(0),
	_length(1000)
{}
Animation::~Animation(void) {}

void Animation::Update(Timer& timer)
{
	if (_frames.empty())
		return;

	_previousFrame = _currentFrame;

	_currentTime += timer.timeBetweenFrames();

	while (_currentTime >= _length)
	{
		_currentTime -= _length;
	}

	float frameLength = _length / _frames.size();
	_currentFrame = static_cast<int>(_currentTime / frameLength);

}

void Animation::AddFrame(Vector2(frames),
	Vector2(frameSize),
	float textureWidth, float textureHeigth,
	float durationInSecs)
{
	_length = durationInSecs * 1000;

	float u0 = (frames.x) / textureWidth;
	float u1 = ((frames.x) + frameSize.x) / textureWidth;

	float v0 = 1.0f - (frames.y / textureHeigth);
	float v1 = 1.0f - ((frames.y + frameSize.y) / textureHeigth);

	Frame frame;
	frame.width = frameSize.x;
	frame.height = frameSize.y;

	frame.uvCoords[0] = { u0, v1 }; // abajo izquierda
	frame.uvCoords[1] = { u1, v1 }; // abajo derecha
	frame.uvCoords[2] = { u0, v0 }; // arriba izquierda
	frame.uvCoords[3] = { u1, v0 }; // arriba derecha

	_frames.push_back(frame);
}
void Animation::AddFrames(Vector2(frames),
	Vector2(frameSize), float textureWidth,
	float textureHeigth,
	float durationInSecs,
	int frameCount)
{
	for (int i = 0; i < frameCount; i++)
	{
		AddFrame({ frames.x + (frameSize.x * i), frames.y },
			{ frameSize.x, frameSize.y },
			textureWidth, textureHeigth,
			durationInSecs);
	}
}

std::vector<Frame>& Animation::GetFrames()
{
	return _frames;
}

bool Animation::HasFrameChanged()
{
	return _currentFrame != _previousFrame;
}

int Animation::CurrentFrame()
{
	return _currentFrame;
}
