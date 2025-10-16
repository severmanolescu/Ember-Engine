#include <Animator.h>

Animator::Animator(std::shared_ptr<Animation> animation, std::shared_ptr<SpriteRender> renderer) :
	animation(animation),
	renderer(renderer)
{
	isPlaying = GLFW_TRUE;

	frameWidth = 1.0f / animation->maxFrame;

	timer = 0.0f;

	curFrame = 0;

	renderer->loadTexture(animation->path);
	renderer->setTextureRect(animation->startU + frameWidth * curFrame, animation->startV, animation->width, animation->height);
}

void Animator::setAnimation(std::shared_ptr<Animation> animation) {
	this->animation = animation;
	renderer->loadTexture(animation->path);
	renderer->setTextureRect(animation->startU + frameWidth * curFrame, animation->startV, animation->width, animation->height);
}

void Animator::update(float deltaTime) {
	if (!isPlaying || !renderer || !animation) return;

	timer += deltaTime;

	if (timer >= animation->frameTime) {
		timer = 0.0f;

		if (++curFrame >= animation->maxFrame) {
			if (animation->loop) {
				curFrame = 0;
			}
			else {
				curFrame = animation->maxFrame - 1;
				isPlaying = false;
			}
		}

		renderer->setTextureRect(animation->startU + frameWidth * curFrame, animation->startV, animation->width, animation->height);
	}
}

void Animator::setTriger(std::string trigger) {
	std::shared_ptr<Animation> newAnimation = animation->setTrigger(trigger);

	if (nullptr != newAnimation) {
		setAnimation(newAnimation);
	}
}

void Animator::setVariable(std::string variableName, std::variant<std::monostate, float, int, bool> variableValue) {
	std::shared_ptr<Animation> newAnimation = animation->setVariable(variableName, variableValue);

	if (nullptr != newAnimation) {
		setAnimation(newAnimation);
	}
}
