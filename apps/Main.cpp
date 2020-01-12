// make sure the modern opengl headers are included before any others
//#include <GL/gl.h>

#include <GL/glew.h>
//#define __gl_h_

#include <Eigen/Core>
//#include <igl/frustum.h>
//#include <igl/get_seconds.h>
//#include <igl/read_triangle_mesh.h>
//#define GLFW_INCLUDE_GLU
#include <GLFW/glfw3.h>

#include <chrono>
#include <iostream>
#include <string>
#include <thread>

#include "ShaderManager.h"
#include "Camera.h"

#include "Bezier.h"
#include "CatmullRom.h"
#include "NewtonSolver.h"
#include "SplineCollDet.h"
#include "SplineHelper.h"
#include "AccelerationStructures.h"
#include "Mesh.h"
#include "BilinearSurface.h"
#include "RodSurface.h"

#include <unsupported/Eigen/NonLinearOptimization>

//#define degreesToRadians(angleDegrees) (angleDegrees * M_PI / 180.0)

//test
// width, height, shader id, vertex array object
int w = 800, h = 600;
double highdpi = 1;
GLuint prog_id = 0;
GLenum fill_mode = GL_LINE;

GLFWwindow *window;

Camera g_camera;
ShaderManager g_shaderManager;
ShaderManager g_shaderTess;
bool g_toggle_F = false;
GLuint g_mvpID;
GLuint g_mvID;
GLuint g_normalID;
GLuint g_colorID;
GLuint g_lightID;


void mouse_button_callback(GLFWwindow* window, int button, int action, int mods)
{
	double xpos, ypos;
	glfwGetCursorPos(window, &xpos, &ypos);
	g_camera.SetPos(button,action,xpos,ypos);
}

void cursor_position_callback(GLFWwindow* window, double xpos, double ypos)
{
	g_camera.Move2D(xpos, ypos);
}

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
	if (action != GLFW_PRESS)
		return;
	switch (key)
	{
		case GLFW_KEY_ESCAPE:
			glfwSetWindowShouldClose(window, GL_TRUE);
			break;
		case GLFW_KEY_I:
			if (fill_mode == GL_LINE)
				fill_mode = GL_FILL;
			else if (fill_mode == GL_FILL)
				fill_mode = GL_POINT;
			else if (fill_mode == GL_POINT)
				fill_mode = GL_LINE;
			glPolygonMode(GL_FRONT_AND_BACK, fill_mode);
			break;
		case GLFW_KEY_F:
			g_toggle_F = !g_toggle_F;
		default:
			break;
	}
}

void processInput(GLFWwindow* window)
{
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
		glfwSetWindowShouldClose(window, true);

	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
		g_camera.Move(FORWARD);
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
		g_camera.Move(BACK);
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
		g_camera.Move(LEFT);
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
		g_camera.Move(RIGHT);
}


struct Example7
{
	RodSurfaceV6 colon;
	ShaderManager tessShader;
	ShaderManager colonFlashlight;
	ShaderManager* pShader;
	ShaderManager meshShader;

	RodSurfaceV6 endo;

	std::vector<Mesh> leavesMeshA, leavesMeshB; // debug
	Line* line; // debug
	std::vector<Mesh> spheres; // debug
	Mesh s;
	std::vector<NodeV7*> leavesA, leavesB;
	float collisionCheckTimeTotal = 0.0f;
	unsigned int frameCounter = 0;
	CollisionResult r;

	SplineCollDet collDet;

	Example7()
	{
		tessShader.CompileShader("shader/BilinearPatch.vert", GLSLShader::VERTEX); 
		tessShader.CompileShader("shader/BilinearPatch.frag", GLSLShader::FRAGMENT);
		tessShader.CompileShader("shader/BilinearPatch.tcs", GLSLShader::TESS_CONTROL);
		tessShader.CompileShader("shader/BilinearPatch.tes", GLSLShader::TESS_EVALUATION);
		tessShader.AddAttribute("inVertex");
		tessShader.AddAttribute("inNormal");
		tessShader.LinkShaders();


		colonFlashlight.CompileShader("shader/ColonFlashlight.vert", GLSLShader::VERTEX); 
		colonFlashlight.CompileShader("shader/ColonFlashlight.frag", GLSLShader::FRAGMENT);
		colonFlashlight.CompileShader("shader/ColonFlashlight.tcs", GLSLShader::TESS_CONTROL);
		colonFlashlight.CompileShader("shader/ColonFlashlight.tes", GLSLShader::TESS_EVALUATION);
		colonFlashlight.AddAttribute("inVertex");
		colonFlashlight.AddAttribute("inNormal");
		colonFlashlight.LinkShaders();


		meshShader.CompileShader("shader/Object.vert", GLSLShader::VERTEX); 
		meshShader.CompileShader("shader/Object.frag", GLSLShader::FRAGMENT);
		meshShader.AddAttribute("inVertex");
		meshShader.AddAttribute("inNormal");
		//meshShader.AddAttribute("inTexCoord");
		meshShader.LinkShaders();

		Eigen::Affine3f model;
		model = Eigen::AngleAxisf(M_PI, Eigen::Vector3f::UnitY()) * Eigen::AngleAxisf(-0.5f*M_PI, Eigen::Vector3f::UnitX());
		model = model * Eigen::Scaling(Eigen::Vector3f(7,7,7));
		colon.m_surface.m_mesh.m_model = model;
		colon.m_surface.m_mesh.m_color = Eigen::Vector4f(0.968, 0.407, 0.490, 1.0);
		
		LoadSplineModel("VolumetricSpline.txt", colon.m_splineModel);
		colon.GenerateSurface();

		colon.m_surface.m_mesh.m_primitiveMode = GL_PATCHES;
		glPatchParameteri( GL_PATCH_VERTICES, 4 );

		// Set up Endo
		endo.m_surface.m_mesh.m_model = model;
		endo.m_surface.m_mesh.m_color = Eigen::Vector4f(0.1, 0.1, 0.1, 1.0);
		//endo.m_splineModel.uniformRadius = 0.005f;
		
		LoadSplineModel("VolumetricSpline.txt", endo.m_splineModel);
		TransformSplineModelToUniformRadius(endo.m_splineModel, 0.005f);

		endo.GenerateSurface();
		endo.m_surface.m_mesh.m_primitiveMode = GL_PATCHES;

		//// Collsion det
		//collDet.CollisionCheck(endo.m_splineModel, colon.m_splineModel);
		//auto start = std::chrono::high_resolution_clock::now();
		//ConstructLeavesBilinearSurfaceV7(endo.m_splineModel, collDet.leavesA);
		//ConstructLeavesBilinearSurfaceV7(colon.m_splineModel, collDet.leavesB);

		////std::cout << leavesB.size() << std::endl;

		////GenerateSphereFromLeavesV6(leavesA, leavesMeshA);
		////GenerateAABBFromLeavesV7(leavesA, spheres);

		////for (Mesh& sphere : spheres)
		////{
		////	sphere.m_color = Eigen::Vector4f(1,0,0,1);
		////	sphere.m_model = model * sphere.m_model;
		////	sphere.Buffer();
		////}

		//NodeV7* rootA = BottomUpBVTreeV7(collDet.leavesA);
		//NodeV7* rootB = BottomUpBVTreeV7(collDet.leavesB);

		////r.SetLeavesEndo(leavesA);
		//// Single thread
		//BVHCollisionBilinearSurfaceV7(rootA, rootB, r);
		////BVHCollisionBilinearSurfaceParallelV7(rootA, rootB, r);
		////r.DistPairsSampleInParallel();

		//r.endoRadius = endo.m_splineModel.uniformRadius;
		//r.CalcCollisionPointsBilinear();
		//auto end = std::chrono::high_resolution_clock::now();
		//std::cout << "Collision check time (micro sec): " << std::chrono::duration_cast<std::chrono::microseconds>(end - start).count() << std::endl;
		//std::cout << "Number of coll points: " << r.linePoints.size() << std::endl;	

		line = new Line(1000, collDet.r.linePoints);
		line->m_model = model;
		line->m_colorID = g_colorID;
		line->m_mvpID = g_mvpID;
		line->m_color = Eigen::Vector4f(0.0, 0.8, 0.5, 1.0);


		//GenerateAABBFromTreeV7(rootB, spheres);
		//for (Mesh& sphere : spheres)
		//{
		//	sphere.m_color = Eigen::Vector4f(1,0,0,1);
		//	sphere.m_model = model * sphere.m_model;
		//	sphere.Buffer();
		//}

		//AABB aabb;
		//aabb.min = Eigen::Vector3f(0,0,-1);
		//aabb.max = Eigen::Vector3f(1,1,0);
		//GenerateAABBMesh(s, aabb);
		//s.m_color = Eigen::Vector4f(1,0,0,1);
		//s.Buffer();

		collDet.r.controlRadiiSegments = 10;
		collDet.r.controlPointSegments = 10;
	}

	void Draw(float dt)
	{
		Animate(dt);

		auto start = std::chrono::high_resolution_clock::now();
		collDet.CollisionCheck(endo.m_splineModel, colon.m_splineModel);
		auto end = std::chrono::high_resolution_clock::now();

		float collisionCheckTime = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
		collisionCheckTimeTotal += collisionCheckTime;
		++frameCounter;
		std::cout << "Collision check time (micro sec): " << collisionCheckTime << std::endl;
		std::cout << "Collision check time avg (micro sec): " << collisionCheckTimeTotal / static_cast<float>(frameCounter) << std::endl;
		std::cout << "Num collision points: " << collDet.r.linePoints.size() << std::endl;	
		//std::cout << "Collision check time (micro sec): " << std::chrono::duration_cast<std::chrono::microseconds>(end - start).count() << std::endl;
		//std::cout << "Num collision points: " << collDet.r.linePoints.size() << std::endl;	
		
		line->m_vertices = collDet.r.linePoints;
		line->Buffer();

		if (g_toggle_F)
		{
			pShader = &colonFlashlight;
			pShader->Use();

			Eigen::Matrix4f mvp = g_camera.MVP * colon.m_surface.m_mesh.m_model.matrix();
			colonFlashlight.SetUniform("ModelViewProjection", mvp);
			Eigen::Matrix4f modelview = colon.m_surface.m_mesh.m_model.matrix();
			colonFlashlight.SetUniform("ModelView", modelview);
			Eigen::Matrix4f normalMatrix = (modelview.inverse()).transpose();
			colonFlashlight.SetUniform("NormalMatrix", normalMatrix);
		
			colonFlashlight.SetUniform("material.ambient", Eigen::Vector3f(0.968, 0.407, 0.490));
			colonFlashlight.SetUniform("material.diffuse", Eigen::Vector3f(0.968, 0.407, 0.490));
			colonFlashlight.SetUniform("material.specular", Eigen::Vector3f(0.968, 0.407, 0.490));
			colonFlashlight.SetUniform("material.shininess", 32.0f);

			colonFlashlight.SetUniform("light.position", g_camera.camera_position);
			colonFlashlight.SetUniform("light.direction", g_camera.camera_direction);
			colonFlashlight.SetUniform("light.cutOff", std::cos(degreesToRadians(12.5f)));
			colonFlashlight.SetUniform("light.outerCutOff", std::cos(degreesToRadians(17.5f)));

			colonFlashlight.SetUniform("light.ambient", Eigen::Vector3f(0.2f, 0.2f, 0.2f));
			colonFlashlight.SetUniform("light.diffuse", Eigen::Vector3f(0.8f, 0.8f, 0.8f));
			colonFlashlight.SetUniform("light.specular", Eigen::Vector3f(1.0f, 1.0f, 1.0f));

			colonFlashlight.SetUniform("light.constant", 1.0f);
			colonFlashlight.SetUniform("light.linear", 0.09f);
			colonFlashlight.SetUniform("light.quadratic", 0.032f);

			colon.m_surface.Draw(g_camera);
			pShader->UnUse();
		}
		else
		{
			pShader = &tessShader;
			pShader->Use();

			Eigen::Matrix4f mvp = g_camera.MVP * colon.m_surface.m_mesh.m_model.matrix();
			tessShader.SetUniform("ModelViewProjection", mvp);
			Eigen::Matrix4f modelview = g_camera.view * colon.m_surface.m_mesh.m_model.matrix();
			tessShader.SetUniform("ModelView", modelview);
			Eigen::Matrix4f normalMatrix = (modelview.inverse()).transpose();
			tessShader.SetUniform("NormalMatrix", normalMatrix);

			tessShader.SetUniform("ObjectColor", colon.m_surface.m_mesh.m_color);

			Eigen::Vector4f lightPos {10.0, 10.0, 10.0, 1.0};
			Eigen::Vector4f l = g_camera.view * lightPos;
			//Eigen::Vector3f lightEye(l[0],l[1],l[2]);
			Eigen::Vector3f lightEye = Eigen::Vector3f(l[0],l[1],l[2]) / l[3];
			tessShader.SetUniform("ObjectColor", lightEye);

			colon.m_surface.Draw(g_camera);

			mvp = g_camera.MVP * endo.m_surface.m_mesh.m_model.matrix();
			tessShader.SetUniform("ModelViewProjection", mvp);
			modelview = g_camera.view * endo.m_surface.m_mesh.m_model.matrix();
			tessShader.SetUniform("ModelView", modelview);
			normalMatrix = (modelview.inverse()).transpose();
			tessShader.SetUniform("NormalMatrix", normalMatrix);

			tessShader.SetUniform("ObjectColor", endo.m_surface.m_mesh.m_color);

			//lightPos {10.0, 10.0, 10.0, 1.0};
			l = g_camera.view * lightPos;
			//Eigen::Vector3f lightEye(l[0],l[1],l[2]);
			lightEye = Eigen::Vector3f(l[0],l[1],l[2]) / l[3];
			tessShader.SetUniform("ObjectColor", lightEye);

			endo.m_surface.Draw(g_camera);

			pShader->UnUse();
		}


		g_shaderManager.Use();

		line->Draw(g_camera);

		g_shaderManager.UnUse();

		meshShader.Use();
		//for (Mesh& s : leavesMeshB)
		for (Mesh& s : spheres)
		{
			Eigen::Matrix4f mvp = g_camera.MVP * s.m_model.matrix();
			meshShader.SetUniform("ModelViewProjection", mvp);
			Eigen::Matrix4f modelview = g_camera.view * s.m_model.matrix();
			meshShader.SetUniform("ModelView", modelview);
			Eigen::Matrix4f normalMatrix = (modelview.inverse()).transpose();
			meshShader.SetUniform("NormalMatrix", normalMatrix);
			meshShader.SetUniform("ObjectColor", s.m_color);
			Eigen::Vector4f lightPos {10.0, 10.0, 10.0, 1.0};
			Eigen::Vector4f l = g_camera.view * lightPos;
			Eigen::Vector3f lightEye = Eigen::Vector3f(l[0],l[1],l[2]) / l[3];
			meshShader.SetUniform("ObjectColors", lightEye);
			s.Draw(g_camera);
		}
			Eigen::Matrix4f mvp = g_camera.MVP * s.m_model.matrix();
			meshShader.SetUniform("ModelViewProjection", mvp);
			Eigen::Matrix4f modelview = g_camera.view * s.m_model.matrix();
			meshShader.SetUniform("ModelView", modelview);
			Eigen::Matrix4f normalMatrix = (modelview.inverse()).transpose();
			meshShader.SetUniform("NormalMatrix", normalMatrix);
			meshShader.SetUniform("ObjectColor", s.m_color);
			Eigen::Vector4f lightPos {10.0, 10.0, 10.0, 1.0};
			Eigen::Vector4f l = g_camera.view * lightPos;
			Eigen::Vector3f lightEye = Eigen::Vector3f(l[0],l[1],l[2]) / l[3];
			meshShader.SetUniform("ObjectColors", lightEye);
			s.Draw(g_camera);
		meshShader.UnUse();

	}

	void Animate(float dt)
	{
		static float time = 0.0f;
		static Eigen::Vector3f baseCP = endo.m_splineModel.controlPoints[50];
		float angleSpeed = M_PI/16.0f;
		time += dt * 1000.0f * angleSpeed;
		static Eigen::Vector3f d = Eigen::Vector3f(1,0,0) * 0.01f;
		endo.m_splineModel.controlPoints[50] = baseCP + d * std::sin(time * 10.0f); 
		endo.GenerateSurface();
	}
};


int main(int argc, char *argv[])
{
  using namespace std;

  if (!glfwInit())
  {
    cerr << "Could not initialize glfw" << endl;
    return EXIT_FAILURE;
  }
  const auto &error = [](int error, const char *description) { cerr << description << endl; };

  glfwSetErrorCallback(error);
  glfwWindowHint(GLFW_SAMPLES, 4);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
  glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
  GLFWwindow *window = glfwCreateWindow(w, h, "Spline Collision Detection | Demo", NULL, NULL);
  if (!window)
  {
    glfwTerminate();
    cerr << "Could not create glfw window" << endl;
    return EXIT_FAILURE;
  }

  glfwMakeContextCurrent(window);

  GLenum ret = glewInit();
  if (!glewIsSupported("GL_VERSION_4_1"))
  {
    fprintf(stderr, "ERROR: Support for necessary OpenGL extensions missing.\n");
    std::cout << glewGetErrorString(ret) << std::endl;
    fflush(stderr);
    return 1;
  }

  int major, minor, rev;
  major = glfwGetWindowAttrib(window, GLFW_CONTEXT_VERSION_MAJOR);
  minor = glfwGetWindowAttrib(window, GLFW_CONTEXT_VERSION_MINOR);
  rev = glfwGetWindowAttrib(window, GLFW_CONTEXT_REVISION);
  printf("OpenGL version recieved: %d.%d.%d\n", major, minor, rev);
  printf("Supported OpenGL is %s\n", (const char *)glGetString(GL_VERSION));
  printf("Supported GLSL is %s\n", (const char *)glGetString(GL_SHADING_LANGUAGE_VERSION));

  glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
  const auto &reshape = [](GLFWwindow *window, int w, int h) { ::w = w, ::h = h; g_camera.SetViewport(0,0,w,h);};
  glfwSetWindowSizeCallback(window, reshape);

  {
    int width, height;
    glfwGetFramebufferSize(window, &width, &height);
    int width_window, height_window;
    glfwGetWindowSize(window, &width_window, &height_window);
    highdpi = width / width_window;
    reshape(window, width_window, height_window);
  }
	glfwSetMouseButtonCallback(window, mouse_button_callback);
	glfwSetCursorPosCallback(window, cursor_position_callback);	
	glfwSetKeyCallback(window, key_callback);

  //Setup camera
	g_camera.SetMode(FREE);
	g_camera.SetPosition(Eigen::Vector3f(0, 0, 5));
	g_camera.SetLookAt(Eigen::Vector3f(0, 0, -1));
	g_camera.SetClipping(.1, 1000);
	g_camera.SetFOV(45.0f);

	glEnable(GL_CULL_FACE);
	glEnable(GL_DEPTH_TEST);
	//glEnable(GL_BLEND);
	//glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glPolygonMode(GL_FRONT_AND_BACK, fill_mode);

	g_shaderManager.CompileShader("shader/Object.vert", GLSLShader::VERTEX); 
	g_shaderManager.CompileShader("shader/Object.frag", GLSLShader::FRAGMENT);
	g_shaderManager.AddAttribute("inVertex");
	g_shaderManager.AddAttribute("inNormal");
	//g_shaderManager.AddAttribute("vertexNormal");
	g_shaderManager.LinkShaders();
	g_mvpID = g_shaderManager.GetUniformLocation("ModelViewProjection");
	g_mvID = g_shaderManager.GetUniformLocation("ModelView");
	g_normalID = g_shaderManager.GetUniformLocation("NormalMatrix");
	g_colorID = g_shaderManager.GetUniformLocation("ObjectColor");
	g_lightID = g_shaderManager.GetUniformLocation("LightPos");	
	

	Example7 example7;

	float dt = 0.0f;

	unsigned int frameCounter = 0;
  // Main display routine
  while (!glfwWindowShouldClose(window))
  {
    double tic = glfwGetTime();
    // clear screen and set viewport
    glClearColor(0.9, 0.9, 0.9, 0.);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		
		processInput(window);

		g_camera.Update();
		Eigen::Matrix4f projView = g_camera.MVP;

		example7.Draw(dt);

    glfwSwapBuffers(window);

    {
      glfwPollEvents();
      // In microseconds
			dt = (glfwGetTime() - tic) / 1000.0f;
      double duration = 1000. * (dt);
      const double min_duration = 1000000. / 60.;
      if (duration < min_duration)
      {
        std::this_thread::sleep_for(std::chrono::microseconds((int)(min_duration - duration)));
      }
    }
		
		if (frameCounter++ == 1000)
			break;
  }
  glfwDestroyWindow(window);
  glfwTerminate();
  return EXIT_SUCCESS;
}

