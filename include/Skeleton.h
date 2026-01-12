#ifndef SKELETON_H
#define SKELETON_H

#include <memory>
#include "Joint.h"
#include "Tokenizer.h"

class Skeleton {
public:
    // Constructor and Destructor
    Skeleton();
    ~Skeleton();

    struct DOFInfo {
    std::string name;  // e.g. "jointA.rx"
    float* valuePtr;    // pointer to the joint’s actual DOF variable
    };

    // Properties
    std::shared_ptr<Joint> rootJoint; // Root joint of the skeleton

    // Methods
    bool loadFromFile(const std::string& filename); // Load skeleton from file
    std::shared_ptr<Joint> loadJoint(Tokenizer& tokenizer); // Recursive joint loading
    void update(); // Update all joints starting from the root
    // void draw(const glm::mat4& viewProjMatrix, GLuint shaderProgram); // Draw the skeleton
    void draw();
    glm::mat4 GetWorldMatrix(int jointIndex) const;

    void gatherDOFs(); 
    std::vector<DOFInfo> allDOFs;
    
    std::vector<Joint*> jointList;
    void gatherJoints(std::shared_ptr<Joint> joint);
    int GetNumJoints() const { return (int)jointList.size(); 

    
    }
    
};

#endif // SKELETON_H
