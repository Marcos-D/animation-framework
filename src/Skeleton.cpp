#include "Skeleton.h"
#include "Joint.h"
#include <iostream>

Skeleton::Skeleton() : rootJoint(nullptr) {}

Skeleton::~Skeleton() {}

bool Skeleton::loadFromFile(const std::string& filename) {
    Tokenizer tokenizer;
    if (!tokenizer.Open(filename.c_str())) {
        std::cerr << "Failed to open file: " << filename << std::endl;
        return false;
    }

    // read the top-level "balljoint" token
    tokenizer.FindToken("balljoint");
    // parse the root joint
    rootJoint = loadJoint(tokenizer);

    tokenizer.Close();

    jointList.clear();
    gatherJoints(rootJoint);
    return (rootJoint != nullptr);
}

void Skeleton::gatherJoints(std::shared_ptr<Joint> joint) {
    if (!joint) return;
    // Add the raw pointer to jointList
    jointList.push_back(joint.get());

    // Recurse on children
    for (auto &child : joint->children) {
        gatherJoints(child);
    }
}

void Skeleton::gatherDOFs()
{
    allDOFs.clear();
    for (auto* j : jointList) {
        // If the Joint has dofs: float rx, ry, rz, we push them:
        allDOFs.push_back({ j->name + ".rx", &(j->pose.x) });
        allDOFs.push_back({ j->name + ".ry", &(j->pose.y) });
        allDOFs.push_back({ j->name + ".rz", &(j->pose.z) });
    }
}
glm::mat4 Skeleton::GetWorldMatrix(int jointIndex) const {
    if (jointIndex < 0 || jointIndex >= (int)jointList.size()) {
        return glm::mat4(1.0f);
    }
    return jointList[jointIndex]->worldTransform;
}


std::shared_ptr<Joint> Skeleton::loadJoint(Tokenizer &tokenizer) 
{
    std::shared_ptr<Joint> joint = std::make_shared<Joint>();
    if (!rootJoint) {
        joint->isRoot = true;
        rootJoint = joint;
    }

    // The line we already saw was "balljoint" in the caller.
    // Now read the next token as the joint's name:
    char nameBuffer[256];
    tokenizer.GetToken(nameBuffer);
    std::string jointName = nameBuffer;
    joint->name = jointName;

    // Next, we expect a '{'
    tokenizer.FindToken("{");
    
    while (true) {
        // Grab the next token
        if (!tokenizer.GetToken(nameBuffer)) {
            std::cerr << "Error: Unexpected EOF inside joint block" << std::endl;
            return nullptr;
        }
        std::string token(nameBuffer);

        if (token == "offset") {
            joint->offset.x = tokenizer.GetFloat();
            joint->offset.y = tokenizer.GetFloat();
            joint->offset.z = tokenizer.GetFloat();

            // if (rootJoint == nul) {  
            //     joint->offset = -joint->offset;
            // }
        }
        else if (token == "boxmin") {
            joint->boxmin.x = tokenizer.GetFloat();
            joint->boxmin.y = tokenizer.GetFloat();
            joint->boxmin.z = tokenizer.GetFloat();
        }
        else if (token == "boxmax") {
            joint->boxmax.x = tokenizer.GetFloat();
            joint->boxmax.y = tokenizer.GetFloat();
            joint->boxmax.z = tokenizer.GetFloat();
        }
        else if (token == "rotxlimit") {
            joint->rotxlimit.x = tokenizer.GetFloat();  
            joint->rotxlimit.y = tokenizer.GetFloat();  
        }
        else if (token == "rotylimit") {
            joint->rotylimit.x = tokenizer.GetFloat();
            joint->rotylimit.y = tokenizer.GetFloat();
        }
        else if (token == "rotzlimit") {
            joint->rotzlimit.x = tokenizer.GetFloat();
            joint->rotzlimit.y = tokenizer.GetFloat();
        }
        else if (token == "pose") {
            float px = tokenizer.GetFloat();
            float py = tokenizer.GetFloat();
            float pz = tokenizer.GetFloat();
            // clamp for limits
            px = glm::clamp(px, joint->rotxlimit.x, joint->rotxlimit.y);
            py = glm::clamp(py, joint->rotylimit.x, joint->rotylimit.y);
            pz = glm::clamp(pz, joint->rotzlimit.x, joint->rotzlimit.y);
            joint->pose = glm::vec3(px, py, pz);
            joint->rx = px;
            joint->ry = py;
            joint->rz = pz;

            // std::cout << "Joint " << jointName 
            //   << ": rx=" << joint->rx 
            //   << ", ry=" << joint->ry 
            //   << ", rz=" << joint->rz << "\n";
        }
        else if (token == "balljoint") {
            // child joint, parse recursively:
            std::shared_ptr<Joint> child = loadJoint(tokenizer);
            child->parent = joint.get();
            if (child) {
                joint->children.push_back(child);
            }
        }
        else if (token == "}") {
            // end
            break;
        }
        else {
            // handle skips
            tokenizer.SkipLine();
        }
    }

    return joint;
}


void Skeleton::update() {
    if (rootJoint) {
        rootJoint->update(glm::mat4(1.0f)); // Start with the identity matrix
    }
}

void Skeleton::draw() {
    // glUseProgram(shaderProgram);
    if (rootJoint) {
        rootJoint->draw();
    }
}


