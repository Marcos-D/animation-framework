#pragma once
#include <string>
#include <vector>
#include <glm/glm.hpp>
#include <GL/glew.h>
#include "Skeleton.h"

// Simple struct for a triangle face
struct Triangle {
    int i0, i1, i2;
};

class Skin
{
public:
    // Load data from a .skin file
    bool loadFromFile(const std::string &filename);

    // Compute skinned positions each frame using the Skeleton’s transforms
    void update(const Skeleton* skeleton);

    // Draw the skin’s triangles
    void draw(const glm::mat4 &viewProjMatrix, GLuint shaderProgram);

private:

    // Original positions & normals in "bind pose"
    std::vector<glm::vec3> bindPositions;
    std::vector<glm::vec3> bindNormals;

    // For each vertex, we store a list of (jointIndex, weight)
    // e.g., vertexWeights[v] is a vector of all joint influences for vertex v.
    struct WeightPair {
        int jointIndex;
        float weight;
    };
    std::vector< std::vector<WeightPair> > vertexWeights;

    // Triangles
    std::vector<Triangle> triangles;

    // One "bind matrix" per joint from the .skin file.
    // Depending on the file, these might already be the inverse matrices, or the normal bind pose.
    std::vector<glm::mat4> bindMatrices; 

    // The final, per-vertex result after blending
    std::vector<glm::vec3> skinnedPositions;
    std::vector<glm::vec3> skinnedNormals;
};
