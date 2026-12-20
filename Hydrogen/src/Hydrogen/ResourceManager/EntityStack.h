#pragma once

#include "../Core/Core.h"
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

namespace Hydrogen::ResourceManager::Entity {
	enum class TransformMode {
		GLOBAL = 0,
		RELATIVE = 1,
	};

	class Entity {
		public:
			Entity(const std::string& debugName = "Entity"):m_debugName(debugName) {}	

			void translate(glm::vec3 dpos, std::vector<TransformMode> moveMode = {TransformMode::GLOBAL, TransformMode::GLOBAL, TransformMode::GLOBAL}) {
				glm::vec3 x;
				glm::vec3 y;
				glm::vec3 z;
				
				//global movement
				if(moveMode[0] == TransformMode::GLOBAL) { x = glm::vec3(1.0f, 0.0f, 0.0f); }
				if(moveMode[1] == TransformMode::GLOBAL) { y = glm::vec3(0.0f, 1.0f, 0.0f); }
				if(moveMode[2] == TransformMode::GLOBAL) { z = glm::vec3(0.0f, 0.0f, 1.0f); }

				//relative movement
				if(moveMode[0] == TransformMode::RELATIVE) { x = glm::cross(dir, glm::vec3(0.0f, 1.0f, 0.0f)); }
				if(moveMode[1] == TransformMode::RELATIVE) { y = glm::cross(x, dir); }
				if(moveMode[2] == TransformMode::RELATIVE) { z = dir; }

				pos += x*dpos.x;
				pos += y*dpos.y;
				pos += z*dpos.z;
			}
			void setRotation(glm::vec3 theta, std::vector<TransformMode> rotationMode = {TransformMode::GLOBAL, TransformMode::GLOBAL, TransformMode::GLOBAL}) {
				//generate axis as specified by the rotation mode
				glm::vec3 up;
				glm::vec3 right;
				glm::vec3 front;

				//global rotations
				if(rotationMode[0] == TransformMode::GLOBAL) { right = glm::vec3(1.0f, 0.0f, 0.0f); }
				if(rotationMode[1] == TransformMode::GLOBAL) { up = glm::vec3(0.0f, 1.0f, 0.0f); }
				if(rotationMode[2] == TransformMode::GLOBAL) { front = glm::vec3(0.0f, 0.0f, -1.0f); }

				//relative rotations
				if(rotationMode[0] == TransformMode::RELATIVE) { right = glm::cross(glm::vec3(0.0f, 1.0f, 0.0f), dir); }
				if(rotationMode[1] == TransformMode::RELATIVE) { up = glm::cross(right, dir); }
				if(rotationMode[2] == TransformMode::RELATIVE) { front = dir; }

				//execute rotation
				glm::quat qX = glm::angleAxis(theta.x, right);
				glm::quat qY = glm::angleAxis(theta.y, up);
				glm::quat qZ = glm::angleAxis(theta.z, front);

				glm::quat combined = qZ * qY * qX;

				dir = glm::normalize(combined * dir);
				angle = theta;
			}
			void rotate(glm::vec3 theta, std::vector<TransformMode> rotationMode = {TransformMode::GLOBAL, TransformMode::GLOBAL, TransformMode::GLOBAL}) {
				setRotation(theta+angle, rotationMode);
			}

			glm::vec3 pos = glm::vec3(0.0f, 0.0f, 0.0f);
			glm::vec3 dir = glm::vec3(0.0f, 0.0f, -1.0f);
			glm::vec3 angle = glm::vec3(0.0f, 0.0f, 0.0f);
			int meshID = 0;
		
		protected:
			std::string m_debugName;
	};

	class EntityStack {
		public:
			EntityStack() = default;
			int addEntity(Hydrogen::Ref<Entity> entity) {
				m_entityStack.push_back(entity);
				return m_entityStack.size()-1;
			}
			Ref<Entity> getEntity(int index) {
				return m_entityStack[index];
			}

		public:
			std::vector<Hydrogen::Ref<Entity>> m_entityStack;
	};
}
