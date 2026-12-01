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
	_previousFrame = _currentFrame;

	_currentTime += timer.timeBetweenFrames();

	while (_currentTime >= _length)
	{
		_currentTime -= _length;
	}

	float frameLength = _length / _frames.size();
	_currentFrame = static_cast<int>(_currentTime / frameLength);

}

void Animation::AddFrame(float frameX, float frameY,
	float frameWidth, float frameHeigth,
	float textureWidth, float textureHeigth,
	float durationInSecs)
{
	_length = durationInSecs * 1000;

	float u0 = (frameX) / textureWidth;
	float u1 = ((frameX) + frameWidth) / textureWidth;

	float v0 = 1.0f - (frameY / textureHeigth);
	float v1 = 1.0f - ((frameY + frameHeigth) / textureHeigth);

	Frame frame;

	frame.uvCoords[0].u = u0;
	frame.uvCoords[0].v = v1;

	frame.uvCoords[1].u = u1;
	frame.uvCoords[1].v = v1;

	frame.uvCoords[3].u = u1;
	frame.uvCoords[3].v = v0;

	frame.uvCoords[2].u = u0;
	frame.uvCoords[2].v = v0;

	_frames.push_back(frame);
}
void Animation::AddFrame(float frameX, float frameY,
	float frameWidth, float frameHeigth,
	float textureWidth, float textureHeigth,
	float durationInSecs,
	int frameCount)
{
	_length = durationInSecs * 1000;

	float frameXIndex = 0;

	for (int i = 0; i < frameCount; i++)
	{
		float u0 = (frameX + frameXIndex) / textureWidth;
		float u1 = ((frameX + frameXIndex)+frameWidth) / textureWidth;

		float v0 = 1.0f - (frameY / textureHeigth);
		float v1 = 1.0f - ((frameY + frameHeigth) / textureHeigth);

		Frame frame;

		frame.uvCoords[0].u = u0;
		frame.uvCoords[0].v = v1;

		frame.uvCoords[1].u = u1;
		frame.uvCoords[1].v = v1;

		frame.uvCoords[3].u = u1;
		frame.uvCoords[3].v = v0;

		frame.uvCoords[2].u = u0;
		frame.uvCoords[2].v = v0;

		_frames.push_back(frame);
		frameXIndex += frameWidth;
	}
}

std::vector<Frame>& Animation::GetFrames()
{
	return _frames;
}

bool Animation::HasFrameChanged()
{
	return _currentFrame == _previousFrame;
}

int Animation::CurrentFrame()
{
	return _currentFrame;
}
