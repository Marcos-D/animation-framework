#include "Joint.h"
#include <glm/gtc/matrix_transform.hpp> // For glm::translate and glm::rotate
#include <Cube.h>
#include <GL/glew.h>
#include <glm/gtc/type_ptr.hpp>

Joint::Joint()
    : offset(0.0f), boxmin(-0.1f), boxmax(0.1f),
      rotxlimit(-100000.0f, 100000.0f), rotylimit(-100000.0f, 100000.0f),
      rotzlimit(-100000.0f, 100000.0f), pose(0.0f), parent(nullptr),
      localTransform(1.0f), worldTransform(1.0f), isRoot(false) {}

Joint::~Joint() {}

void Joint::update(const glm::mat4& parentTransform)
{
    // Build the rotate matrix from pose.x,y,z (assuming stored in radians)
    glm::mat4 rotationX = glm::rotate(glm::mat4(1.0f), pose.x, glm::vec3(1,0,0));
    glm::mat4 rotationY = glm::rotate(glm::mat4(1.0f), pose.y, glm::vec3(0,1,0));
    glm::mat4 rotationZ = glm::rotate(glm::mat4(1.0f), pose.z, glm::vec3(0,0,1));

    glm::mat4 R = rotationZ * rotationY * rotationX;
    // glm::vec3 offsetToUse = offset;
    // if (!isRoot) {
    //     offsetToUse = offset;
    // }
    glm::mat4 T = glm::translate(glm::mat4(1.0f), offset);
    localTransform = T * R;

    // Standard world transform:
    worldTransform = parentTransform * localTransform;

    // Recurse
    for(auto &child : children) {
        child->update(worldTransform);
    }
}


void Joint::draw() {
//     glm::mat4 worldTransform = parentTransform * localTransform;

//     Cube cube(boxmin, boxmax); // Create a cube representing this joint
//     cube.draw(viewProjMatrix * worldTransform, shaderProgram);

//     for (auto& child : children) {
//         child->draw(viewProjMatrix, worldTransform, shaderProgram);
//     }
    glPushMatrix();
    // Multiply the existing MODELVIEW by this joint's local or world transform
    glMultMatrixf(glm::value_ptr(localTransform));

    // e.g. draw the cube immediate-mode with glVertex3f...
    drawCubeImmediateMode(boxmin, boxmax);

    // Recurse
    for (auto& child : children) {
        child->draw();
    }
    glPopMatrix();
}

void Joint::drawCubeImmediateMode(const glm::vec3& boxmin, const glm::vec3& boxmax)
{
    float x1 = boxmin.x, y1 = boxmin.y, z1 = boxmin.z;
    float x2 = boxmax.x, y2 = boxmax.y, z2 = boxmax.z;

    // We can draw each face with GL_QUADS or GL_TRIANGLES.
    // For demonstration, let's do QUADS (assuming your context supports them).
    glBegin(GL_QUADS);

    // +Z face
    glNormal3f(0,0,1);
    glVertex3f(x1,y1,z2);
    glVertex3f(x2,y1,z2);
    glVertex3f(x2,y2,z2);
    glVertex3f(x1,y2,z2);

    // -Z face
    glNormal3f(0,0,-1);
    glVertex3f(x2,y1,z1);
    glVertex3f(x1,y1,z1);
    glVertex3f(x1,y2,z1);
    glVertex3f(x2,y2,z1);

    // +X face
    glNormal3f(1,0,0);
    glVertex3f(x2,y1,z2);
    glVertex3f(x2,y1,z1);
    glVertex3f(x2,y2,z1);
    glVertex3f(x2,y2,z2);

    // -X face
    glNormal3f(-1,0,0);
    glVertex3f(x1,y1,z1);
    glVertex3f(x1,y1,z2);
    glVertex3f(x1,y2,z2);
    glVertex3f(x1,y2,z1);

    // +Y face
    glNormal3f(0,1,0);
    glVertex3f(x1,y2,z2);
    glVertex3f(x2,y2,z2);
    glVertex3f(x2,y2,z1);
    glVertex3f(x1,y2,z1);

    // -Y face
    glNormal3f(0,-1,0);
    glVertex3f(x1,y1,z1);
    glVertex3f(x2,y1,z1);
    glVertex3f(x2,y1,z2);
    glVertex3f(x1,y1,z2);

    glEnd();
}

