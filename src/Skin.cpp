#include "Skin.h"
#include "Tokenizer.h"
#include <iostream>
#include <glm/gtc/matrix_transform.hpp> // for glm::translate, etc.
#include <glm/gtc/type_ptr.hpp>         // for value_ptr if needed

bool Skin::loadFromFile(const std::string &filename)
{
    Tokenizer t;
    if (!t.Open(filename.c_str())) {
        std::cerr << "Failed to open skin file: " << filename << std::endl;
        return false;
    }

    // 1) Parse positions [...]
    t.FindToken("positions");
    int numPos = t.GetInt();
    t.FindToken("{");
    bindPositions.resize(numPos);
    for (int i = 0; i < numPos; i++) {
        float x = t.GetFloat();
        float y = t.GetFloat();
        float z = t.GetFloat();
        bindPositions[i] = glm::vec3(x,y,z);
    }
    t.FindToken("}");

    // 2) Parse normals [...]
    t.FindToken("normals");
    int numNorms = t.GetInt();
    t.FindToken("{");
    bindNormals.resize(numNorms);
    for (int i = 0; i < numNorms; i++) {
        float x = t.GetFloat();
        float y = t.GetFloat();
        float z = t.GetFloat();
        bindNormals[i] = glm::normalize(glm::vec3(x, y, z)); // Ensure normalization
    }
    t.FindToken("}");

    // 3) Parse skinweights [...]
    t.FindToken("skinweights");
    int numWeights = t.GetInt();
    t.FindToken("{");
    vertexWeights.resize(numWeights);
    for (int i = 0; i < numWeights; i++) {
        int nBinds = t.GetInt(); // how many joint influences
        for (int b = 0; b < nBinds; b++) {
            int j = t.GetInt();
            float w = t.GetFloat();
            vertexWeights[i].push_back({ j, w });
        }
    }
    t.FindToken("}");

    // 4) Parse triangles [...]
    t.FindToken("triangles");
    int numTris = t.GetInt();
    t.FindToken("{");
    triangles.resize(numTris);
    for (int i = 0; i < numTris; i++) {
        Triangle tri;
        tri.i0 = t.GetInt();
        tri.i1 = t.GetInt();
        tri.i2 = t.GetInt();
        triangles[i] = tri;
    }
    t.FindToken("}");

    // 5) Parse bindings [...]
    t.FindToken("bindings");
    int numJoints = t.GetInt();
    t.FindToken("{");
    bindMatrices.resize(numJoints);

    for (int i = 0; i < numJoints; i++) {
        t.FindToken("matrix");
        t.FindToken("{");

        // Some .skin files store a 3x4 chunk of floats. Others store 4x4. 
        // Example reading 12 floats (3 rows + translation):
        float ax = t.GetFloat(); float ay = t.GetFloat(); float az = t.GetFloat();
        float bx = t.GetFloat(); float by = t.GetFloat(); float bz = t.GetFloat();
        float cx = t.GetFloat(); float cy = t.GetFloat(); float cz = t.GetFloat();
        float dx = t.GetFloat(); float dy = t.GetFloat(); float dz = t.GetFloat();

        // Construct a 4x4 matrix
        glm::mat4 B(1.0f);
        B[0][0] = ax;  B[1][0] = ay;  B[2][0] = az;  B[3][0] = 0.0f;
        // Row 1 = (bx, by, bz, 0)
        B[0][1] = bx;  B[1][1] = by;  B[2][1] = bz;  B[3][1] = 0.0f;
        // Row 2 = (cx, cy, cz, 0)
        B[0][2] = cx;  B[1][2] = cy;  B[2][2] = cz;  B[3][2] = 0.0f;
        // Row 3 = (dx, dy, dz, 1)
        B[0][3] = dx;  B[1][3] = dy;  B[2][3] = dz;  B[3][3] = 1.0f;

        bindMatrices[i] = glm::transpose(B);

        t.FindToken("}");
    }
    t.FindToken("}");

    t.Close();

    // Allocate space for the final skinned data
    skinnedPositions.resize(bindPositions.size());
    skinnedNormals.resize(bindNormals.size());

    std::cout << "Skin loaded from " << filename << std::endl;
    return true;
}

void Skin::update(const Skeleton* skeleton)
{
    if (!skeleton) {
        // std::cout << "[Skin::update] No skeleton provided. Rendering in bind pose." << std::endl;

        // Render the skin in its original bind pose (undeformed)
        skinnedPositions = bindPositions;
        skinnedNormals = bindNormals;
        return;
    }

    int numJoints = skeleton->GetNumJoints();
    if (numJoints == 0) {
        std::cerr << "[Skin::update] WARNING: Skeleton has no joints! Rendering in bind pose." << std::endl;
        skinnedPositions = bindPositions;
        skinnedNormals = bindNormals;
        return;
    }

    // Ensure we don't access joints that don't exist
    if (numJoints > (int)bindMatrices.size()) {
        std::cerr << "[Skin::update] ERROR: More joints in skeleton than expected!" << std::endl;
        return;
    }

    std::vector<glm::mat4> skinMats(numJoints);
    for (int i = 0; i < numJoints; i++) {
        glm::mat4 W = skeleton->GetWorldMatrix(i);
        glm::mat4 B_inv = glm::inverse(bindMatrices[i]); // Ensure this index exists
        skinMats[i] = W * B_inv;
    }

    size_t numVerts = bindPositions.size();
    for (size_t v = 0; v < numVerts; v++) {
        glm::vec4 blendedPos(0.0f);
        glm::vec4 blendedNorm(0.0f);

        glm::vec4 p4(bindPositions[v], 1.0f);
        glm::vec4 n4(bindNormals[v], 0.0f);

        for (auto &wp : vertexWeights[v]) {
            int jointIndex = wp.jointIndex;

            // If running in skin-only mode, avoid joint lookups
            if (jointIndex >= numJoints) {
                std::cerr << "[Skin::update] ERROR: Vertex refers to non-existent joint!" << std::endl;
                continue;
            }

            float w = wp.weight;
            blendedPos  += w * (skinMats[jointIndex] * p4);
            blendedNorm += w * (skinMats[jointIndex] * n4);
        }

        skinnedPositions[v] = glm::vec3(blendedPos);
        skinnedNormals[v]   = glm::normalize(glm::vec3(blendedNorm));
    }
}



void Skin::draw(const glm::mat4 &viewProjMatrix, GLuint shaderProgram)
{
    // Simple immediate-mode (legacy) example:
    glUseProgram(shaderProgram);
    // glShadeModel(GL_SMOOTH);


    // If your vertex shader expects a uniform MVP:
    glm::mat4 model = glm::mat4(1.0f);
    glm::mat4 mvp = viewProjMatrix * model;

    // Send the transformation matrices to the shader
    GLint loc = glGetUniformLocation(shaderProgram, "viewProj");
    if (loc >= 0) glUniformMatrix4fv(loc, 1, GL_FALSE, &viewProjMatrix[0][0]);

    loc = glGetUniformLocation(shaderProgram, "model");
    if (loc >= 0) glUniformMatrix4fv(loc, 1, GL_FALSE, &model[0][0]);

    // Render each triangle
    glBegin(GL_TRIANGLES);
    for (auto &tri : triangles) {
        // tri has i0, i1, i2
        for (int idx : { tri.i0, tri.i1, tri.i2 }) {
            glNormal3f(skinnedNormals[idx].x,
                       skinnedNormals[idx].y,
                       skinnedNormals[idx].z);
            glVertex3f(skinnedPositions[idx].x,
                       skinnedPositions[idx].y,
                       skinnedPositions[idx].z);
        }
    }
    glEnd();
}
