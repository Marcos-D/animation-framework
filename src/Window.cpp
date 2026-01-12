#include "Window.h"
#include "Skeleton.h"
#include "Skin.h"
#include <glm/gtc/type_ptr.hpp>

// Window Properties
int Window::width;
int Window::height;
const char* Window::windowTitle = "Model Environment";

Skeleton* Window::skeleton = nullptr;
Skin* Window::skin = nullptr;
int Window::currentDOFIndex = 0; 


// Camera Properties
Camera* Cam;

// Interaction Variables
bool LeftDown, RightDown;
int MouseX, MouseY;

// The shader program id
GLuint Window::shaderProgram;

// Constructors and desctructors
bool Window::initializeProgram() {
    // Create a shader program with a vertex shader and a fragment shader.
    shaderProgram = LoadShaders("shaders/shader.vert", "shaders/shader.frag");

    // Check the shader program.
    if (!shaderProgram) {
        std::cerr << "Failed to initialize shader program" << std::endl;
        return false;
    }

    return true;
}

void setLightingUniforms(GLuint shaderProgram) {
    GLint loc;

    loc = glGetUniformLocation(shaderProgram, "LightDir1");
    glUniform3f(loc, 0.5f, 1.0f, 0.5f);

    loc = glGetUniformLocation(shaderProgram, "LightColor1");
    glUniform3f(loc, 1.0f, 1.0f, 1.0f);  // white light

    loc = glGetUniformLocation(shaderProgram, "LightDir2");
    glUniform3f(loc, -0.5f, 1.0f, 0.5f);

    loc = glGetUniformLocation(shaderProgram, "LightColor2");
    glUniform3f(loc, 1.0f, 0.0f, 0.0f);  // red light
}


bool Window::initializeObjects(const std::string& skelFile, const std::string& skinFile) {
    // Load skeleton
    if (!skelFile.empty()) {
        skeleton = new Skeleton();
        if (!skeleton->loadFromFile(skelFile)) {
            std::cerr << "Failed to load skeleton file: " << skelFile << std::endl;
            delete skeleton;
            skeleton = nullptr;
        }
    } else {
        std::cout << "No skeleton file provided. Running in skin-only mode." << std::endl;
        skeleton = nullptr; // Ensure skeleton is null if not provided
    }

    if (skeleton) {
        // After the skeleton is loaded and gatherJoints(...) is done:
        skeleton->gatherDOFs();
    }

    // Load skin (if specified)
    if (!skinFile.empty()) {
        skin = new Skin();
        if (!skin->loadFromFile(skinFile)) {
            std::cerr << "Failed to load skin file: " << skinFile << std::endl;
            return false; // You can decide if this should be fatal or not.
        }
    } else {
        skin = nullptr; // No skin loaded, should only render skeleton
    }

    return true;
}


void Window::cleanUp() {
    // Deallcoate the objects.
    // delete cube;
    delete skeleton;

    // Delete the shader program.
    glDeleteProgram(shaderProgram);
}

// for the Window
GLFWwindow* Window::createWindow(int width, int height) {
    // Initialize GLFW.
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return NULL;
    }

    // 4x antialiasing.
    glfwWindowHint(GLFW_SAMPLES, 4);

    // Create the GLFW window.
    GLFWwindow* window = glfwCreateWindow(width, height, windowTitle, NULL, NULL);

    // Check if the window could not be created.
    if (!window) {
        std::cerr << "Failed to open GLFW window." << std::endl;
        glfwTerminate();
        return NULL;
    }

    // Make the context of the window.
    glfwMakeContextCurrent(window);

    // Initialize GLEW
    glewInit();

    // Set swap interval to 1.
    glfwSwapInterval(0);

    // set up the camera
    Cam = new Camera();
    Cam->SetAspect(float(width) / float(height));

    // initialize the interaction variables
    LeftDown = RightDown = false;
    MouseX = MouseY = 0;

    // Call the resize callback to make sure things get drawn immediately.
    Window::resizeCallback(window, width, height);

    return window;
}

void Window::resizeCallback(GLFWwindow* window, int width, int height) {
    Window::width = width;
    Window::height = height;
    // Set the viewport size.
    glViewport(0, 0, width, height);

    Cam->SetAspect(float(width) / float(height));
}

// update and draw functions
void Window::idleCallback() {
    // Perform any updates as necessary.
    Cam->Update();
    // Switch to projection matrix stack
    glMatrixMode(GL_MODELVIEW_PROJECTION_NV);
    glLoadMatrixf(glm::value_ptr(Cam->GetViewProjectMtx()));

    // cube->update();
    // skeleton->update();
}

void Window::displayCallback(GLFWwindow* window) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    GLint loc = glGetUniformLocation(shaderProgram, "DiffuseColor");
    if(loc>=0) glUniform3f(loc, 1.0f, 1.0f, 1.0f); // pure white

    glm::mat4 proj = Cam->GetProjMtx(); // newly added
    glm::mat4 view = Cam->GetViewMtx(); // newly added

    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf(glm::value_ptr(proj));   // Put the camera projection

    glMatrixMode(GL_MODELVIEW);
    glLoadMatrixf(glm::value_ptr(view));   // Put the camera view
    glUseProgram(shaderProgram);
    setLightingUniforms(shaderProgram); // sets LightDir1, LightColor1, etc.

    if (skeleton) {
        skeleton->update();
    }
    
    if (skin) {
        skin->update(skeleton);
    }

    // std::cout << "Rendering Frame..." << std::endl;

    if (skeleton) {
        // std::cout << "Drawing Skeleton" << std::endl;
        // FOR WASP DEBUG BECAUSE SKELETON WAS TOO BIG BRUH GWAT
        // skeleton->draw();
    }

    if (skin) {
        // std::cout << "Drawing Skin" << std::endl;
        skin->draw(Cam->GetViewProjectMtx(), shaderProgram);
    }

    glfwPollEvents();
    glfwSwapBuffers(window);
}


// helper to reset the camera
void Window::resetCamera() {
    Cam->Reset();
    Cam->SetAspect(float(Window::width) / float(Window::height));
}

// callbacks - for Interaction
void Window::keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    /*
     * TODO: Modify below to add your key callbacks.
     */

    if (action == GLFW_PRESS || action == GLFW_REPEAT) {
        switch (key) {
            case GLFW_KEY_ESCAPE:
                glfwSetWindowShouldClose(window, GL_TRUE);
                break;

            // Move to prev DOF
            case GLFW_KEY_LEFT_BRACKET:  // '['
                currentDOFIndex--;
                if (currentDOFIndex < 0)
                    currentDOFIndex = (int)skeleton->allDOFs.size() - 1;
                break;

            // Move to next DOF
            case GLFW_KEY_RIGHT_BRACKET: // ']'
                currentDOFIndex++;
                if (currentDOFIndex >= (int)skeleton->allDOFs.size())
                    currentDOFIndex = 0;
                break;

            // Decrease current DOF
            case GLFW_KEY_MINUS:
                *(skeleton->allDOFs[currentDOFIndex].valuePtr) -= 0.0872664626 ; // 5 degrees
                break;

            // Increase current DOF
            case GLFW_KEY_EQUAL: // typically the '+' key with shift
                *(skeleton->allDOFs[currentDOFIndex].valuePtr) += 0.0872664626;
                break;

            case GLFW_KEY_R:
                resetCamera();
                break;
        }

        // Print out the current DOF name and value to the console:
        auto &d = skeleton->allDOFs[currentDOFIndex];
        std::cout << "Current DOF: " << d.name << " = " << *(d.valuePtr) << std::endl;
    }
}

void Window::mouse_callback(GLFWwindow* window, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_LEFT) {
        LeftDown = (action == GLFW_PRESS);
    }
    if (button == GLFW_MOUSE_BUTTON_RIGHT) {
        RightDown = (action == GLFW_PRESS);
    }
}

void Window::cursor_callback(GLFWwindow* window, double currX, double currY) {
    int maxDelta = 100;
    int dx = glm::clamp((int)currX - MouseX, -maxDelta, maxDelta);
    int dy = glm::clamp(-((int)currY - MouseY), -maxDelta, maxDelta);

    MouseX = (int)currX;
    MouseY = (int)currY;

    // Move camera
    // NOTE: this should really be part of Camera::Update()
    if (LeftDown) {
        const float rate = 1.0f;
        Cam->SetAzimuth(Cam->GetAzimuth() + dx * rate);
        Cam->SetIncline(glm::clamp(Cam->GetIncline() - dy * rate, -90.0f, 90.0f));
    }
    if (RightDown) {
        const float rate = 0.005f;
        float dist = glm::clamp(Cam->GetDistance() * (1.0f - dx * rate), 0.01f, 1000.0f);
        Cam->SetDistance(dist);
    }
}