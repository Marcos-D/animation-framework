#ifndef JOINT_H
#define JOINT_H

#include <memory>
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <GL/glew.h>
#include <string>

class Joint {
public:
    // Constructor and Destructor
    Joint();
    Joint(const std::string& jointName)
        : name(jointName), rx(0.0f), ry(0.0f), rz(0.0f), offset(0.0f) 
    {}
    ~Joint();

    // Properties
    std::string name;                 // Name of the joint
    float rx, ry, rz;   
    Joint* parent;
    bool isRoot;
    glm::vec3 offset;                 // Offset from parent joint
    glm::vec3 boxmin;                 // Minimum corner of the joint's box
    glm::vec3 boxmax;                 // Maximum corner of the joint's box
    glm::vec2 rotxlimit;              // X rotation limits (min, max)
    glm::vec2 rotylimit;              // Y rotation limits (min, max)
    glm::vec2 rotzlimit;              // Z rotation limits (min, max)
    glm::vec3 pose;                   // Current pose angles (x, y, z)
    glm::mat4 localTransform;         // Local transformation matrix
    glm::mat4 worldTransform;         // World transformation matrix

    std::vector<std::shared_ptr<Joint>> children; // Children of the joint

    // Methods
    void computeLocalTransform(); // Compute local transform from offset and pose
    void update(const glm::mat4& parentTransform); // Update world transform
    // void draw(const glm::mat4& viewProjMatrix, const glm::mat4& parentTransform, GLuint shaderProgram);
    void draw();
    void drawCubeImmediateMode(const glm::vec3& boxmin, const glm::vec3& boxmax);
};

#endif // JOINT_H
