#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>

struct Vec2 {
	float x = 0.0f;
	float y = 0.0f;
};
Vec2 offset;

int main()
{
    if (!glfwInit())
    {
        return -1;
    }

    GLFWwindow* window = glfwCreateWindow(1280, 720, "GameDevelopmentProject", nullptr, nullptr);

    glfwMakeContextCurrent(window);

    if (window == nullptr)
    {
        std::cout << "Error creating window" << std::endl;
        glfwTerminate();
        return -1;
    }

	glfwSetKeyCallback(window, [](GLFWwindow* window, int key, int scancode, int action, int mods)
		{
			if (action == GLFW_PRESS)
			{
                switch (key) {
				    case GLFW_KEY_UP:
                        offset.y += 0.01f;
					    break;
				    case GLFW_KEY_DOWN:
						offset.y -= 0.01f;

					    break;
                    case GLFW_KEY_LEFT:
						offset.x -= 0.01f;

					    break;
				    case GLFW_KEY_RIGHT:
						offset.x += 0.01f;

                        break;
					default:
						break;
                }
			}
		});

    /*load glad*/
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }
    //定义了顶点着色器的源代码。
	//location = 0对应位置顶点属性，location = 1对应颜色顶点属性
    std::string vertexShaderSource = R"(
        #version 330 core
        layout (location = 0) in vec3 position;
        layout (location = 1) in vec3 color;

        uniform vec2 uOffset;

        out vec3 vColor;

        void main()
        {
            vColor = color;
            gl_Position = vec4(position.x + uOffset.x, position.y + uOffset.y, position.z, 1.0);
        }
    )";

    //创建一个空的顶点着色器对象，
    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    const char* vertexShaderCStr = vertexShaderSource.c_str();
	//把创建的着色器源代码传递给顶点着色器对象，
    glShaderSource(vertexShader, 1, &vertexShaderCStr, nullptr);
    //编译附加的源代码。
    glCompileShader(vertexShader);

    GLint success;
    //检查编译状态。
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        char infoLog[512];
        glGetShaderInfoLog(vertexShader, 512, nullptr, infoLog);
        std::cerr << "ERROR:VERTEX_SHADER_COMPILATION_FAILED: " << infoLog << std::endl;
    }
    //创建片段着色器的源码
    std::string fragmentShaderSource = R"(
        #version 330 core
        out vec4 FragColor;
    
        in vec3 vColor;
        uniform vec4 uColor;

        void main()
        {
            FragColor = vec4(vColor, 1.0) * uColor;
        }
    )";

	//创建空的片段着色器对象
    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    const char* fragmentShaderSourceCStr = fragmentShaderSource.c_str();
	//将片段着色器源代码传递给片段着色器对象
    glShaderSource(fragmentShader, 1, &fragmentShaderSourceCStr, nullptr);
	//编译附加的源代码
    glCompileShader(fragmentShader);
	//检查编译状态
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        char infoLog[512];
        glGetShaderInfoLog(fragmentShader, 512, nullptr, infoLog);
        std::cerr << "ERROR:FRAGMENT_SHADER_COMPILATION_FAILED: " << infoLog << std::endl;
    }
    //创建一个空的着色器程序对象。
    GLuint shaderProgram = glCreateProgram();
    //将编译好的顶点着色器附加到程序上。
    glAttachShader(shaderProgram, vertexShader);
	//将编译好的片段着色器附加到程序上。
    glAttachShader(shaderProgram, fragmentShader);
    //链接已附加的着色器。
    glLinkProgram(shaderProgram);
	//检查链接状态
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success)
    {
        char infoLog[512];
        glGetProgramInfoLog(shaderProgram, 512, nullptr, infoLog);
        std::cerr << "ERROR:SHADER_PROGRAM_LINKING_FAILED: " << infoLog << std::endl;
    }
	//链接后可以删除着色器对象
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    std::vector<float> vertices =
    {
        0.5f,  0.5f, 0.0f, 1.0f, 1.0f, 0.0f, // 右上  黄色
        0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f, // 右下  蓝色
       -0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f, // 左下  绿色
       -0.5f,  0.5f, 0.0f, 1.0f, 0.0f, 0.0f  // 左上  红色
    };

    std::vector<unsigned int> indices =
    {
        0, 1, 2,
        0, 2, 3
    };

	//存储顶点数据
    GLuint vbo;
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    //存储顶点索引，避免重复顶点
    GLuint ebo;
    glGenBuffers(1, &ebo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

	//设置顶点属性指针
    GLuint vao;
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);

    glVertexAttribPointer(0, 3, GL_FLOAT, false, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, false, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

	GLint uColorLoc =  glGetUniformLocation(shaderProgram, "uColor");
	GLint uOffsetLoc = glGetUniformLocation(shaderProgram, "uOffset");

    //// 1. 开启剔除功能
    //glEnable(GL_CULL_FACE);

    //// 2. 指定逆时针顺序为正面（默认设置）
    //glFrontFace(GL_CCW);

    //// 3. 指定剔除背面
    //glCullFace(GL_BACK);
    while (!glfwWindowShouldClose(window))
    {   
        //设置颜色：将清除色设置为红色
        glClearColor(1.0f, 1.0f, 0.0f, 0.0f);
        //执行清除：清除颜色缓冲区，使其充满红色
        glClear(GL_COLOR_BUFFER_BIT);

		glUseProgram(shaderProgram);
		glUniform4f(uColorLoc,0.0f, 1.0f, 0.0f, 1.0f);
		glUniform2f(uOffsetLoc, offset.x, offset.y);

		glBindVertexArray(vao);
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);//索引访问。按照 EBO 中存储的索引值，间接地从 VBO 中选取顶点来组成图元。
		//glDrawArrays(GL_TRIANGLES, 0, 3);//顺序访问。按照 VBO 中存储的顺序，依次取出顶点来组成图元。

        //交换双缓冲区
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();

    return 0;
}