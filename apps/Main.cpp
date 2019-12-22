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

//struct Example1
//{
//	Bezier curve1 {Eigen::Vector3f(0,0,0),
//				Eigen::Vector3f(0,1,0),
//				Eigen::Vector3f(1,1,0),
//				Eigen::Vector3f(1,0,0)};
//
//	Bezier curve2 {Eigen::Vector3f(0,0,0.1),
//				Eigen::Vector3f(0,0.8,-0.45),
//				Eigen::Vector3f(1,0.8,-0.45),
//				Eigen::Vector3f(1,0,0.1)};
//
//	BezierDistance* curveCollision;
//
//	Example1 ()
//	{
//		// TEST CURVES (BEZIER)
//		//Bezier curve1(Eigen::Vector3f(0,0,0),
//		//		Eigen::Vector3f(0,1,0),
//		//		Eigen::Vector3f(1,1,0),
//		//		Eigen::Vector3f(1,0,0));
//		curve1.m_colorID = g_colorID;
//		curve1.m_mvpID = g_mvpID;
//		curve1.m_mvID = g_mvID;
//		curve1.m_normalID = g_normalID;
//		curve1.m_lightID = g_lightID;
//		curve1.m_color = Eigen::Vector4f(0.968, 0.407, 0.490, 0.8);
//		curve1.m_radiusRod = 0.2;
//		curve1.m_nSegments = 30;
//
//		curve1.InterpolateSpline();
//		curve1.BufferSpline();
//		curve1.InterpolateRod();
//		curve1.BufferRod();
//
//		//Bezier curve2(Eigen::Vector3f(0,0,0.1),
//		//		Eigen::Vector3f(0,0.8,-0.45),
//		//		Eigen::Vector3f(1,0.8,-0.45),
//		//		Eigen::Vector3f(1,0,0.1));
//		curve2.m_colorID = g_colorID;
//		curve2.m_mvpID = g_mvpID;
//		curve2.m_mvID = g_mvID;
//		curve2.m_normalID = g_normalID;
//		curve2.m_lightID = g_lightID;
//		curve2.m_color = Eigen::Vector4f(0.1, 0.1, 0.1, 0.8);
//		curve2.m_radiusRod = 0.05;
//		curve2.m_nSegments = 30;
//
//		curve2.InterpolateSpline();
//		curve2.BufferSpline();
//		curve2.InterpolateRod();
//		curve2.BufferRod();
//
//		// COLLISION CHECK
//		BezierDistance* curveCollision = new BezierDistance(curve2, curve1, 100);
//		curveCollision->m_colorID = g_colorID;
//		curveCollision->m_color = Eigen::Vector4f(0.0, 0.8, 0.5, 1.0);
//	}
//	~Example1()
//	{
//		delete curveCollision;
//	}
//};

//struct Example2
//{
//	CatmullRom* colon;
//	CatmullRom* endo;
//	// BHV
//	std::vector<Node*> leavesA;
//	std::vector<Node*> leavesB;
//	std::vector<Mesh> leavesMeshA;
//	std::vector<Mesh> leavesMeshB;
//	CollisionResult r;
//	Line* line;
//	std::vector<Mesh> spheresA;
//	std::vector<Mesh> spheresB;
//
//	Example2 ()
//	{
//		// COLON + ENDO (CATMULLROM)
//		std::vector<Eigen::Vector3f> controlPointsColon;
//		LoadControlPoints("splineGLM-lib/spline3Update.txt", controlPointsColon);
//		AddFirstAndLastControlPoint(controlPointsColon);
//		colon = new CatmullRom(controlPointsColon);
//		colon->m_colorID = g_colorID;
//		colon->m_mvpID = g_mvpID;
//		colon->m_mvID = g_mvID;
//		colon->m_normalID = g_normalID;
//		colon->m_lightID = g_lightID;
//		colon->m_color = Eigen::Vector4f(0.968, 0.407, 0.490, 1.0);
//		colon->m_radiusRod = 0.05;
//		colon->m_alpha = 1.0;
//		colon->m_nSegments = 10;
//		colon->m_model = Eigen::Scaling(Eigen::Vector3f(3,3,3));
//		colon->InterpolateSpline();
//		colon->BufferSpline();
//		colon->InterpolateRod();
//		colon->BufferRod();
//
//		std::vector<Eigen::Vector3f> controlPointsEndo;
//		LoadControlPoints("splineGLM-lib/spline3UpdateEndo.txt", controlPointsEndo);
//		AddFirstAndLastControlPoint(controlPointsEndo);
//		endo = new CatmullRom(controlPointsEndo);
//		endo->m_colorID = g_colorID;
//		endo->m_mvpID = g_mvpID;
//		endo->m_mvID = g_mvID;
//		endo->m_normalID = g_normalID;
//		endo->m_lightID = g_lightID;
//		endo->m_color = Eigen::Vector4f(0.1, 0.1, 0.1, 1.0);
//		endo->m_radiusRod = 0.01;
//		endo->m_alpha = 1.0;
//		endo->m_nSegments = 2;
//		endo->m_model = Eigen::Scaling(Eigen::Vector3f(3,3,3));
//		endo->InterpolateSpline();
//		endo->BufferSpline();
//		endo->InterpolateRod();
//		endo->BufferRod();
//
//		endo->m_controlPoints[28] = colon->m_controlPoints[28];
//
//		//CatmullRomDistance colonEndoCollision(endo, colon, controlPointsColon.size() * controlPointsEndo.size() * 30);
//		//colonEndoCollision.m_model = Eigen::Scaling(Eigen::Vector3f(3,3,3));
//		//colonEndoCollision.m_mvpID = g_mvpID;
//		//colonEndoCollision.m_colorID = g_colorID;
//		//colonEndoCollision.m_color = Eigen::Vector4f(0.0, 0.8, 0.5, 1.0);
//
//		r.subRadius = endo->m_radiusRod - colon->m_radiusRod;
//		auto start = std::chrono::high_resolution_clock::now();
//		//curveCollision.DistSampleCPU(50, curve2.m_radiusRod - curve1.m_radiusRod); 
//		//curveCollision.DistAdaptiveSampleCPU(10, 101, curve2.m_radiusRod - curve1.m_radiusRod); 
//		//colonEndoCollision.DistSampleCPU(10, endo.m_radiusRod - colon.m_radiusRod); 
//		//colonEndoCollision.DistAdaptiveSampleCPU(2, 5, endo.m_radiusRod - colon.m_radiusRod);
//
//		ConstructLeavesCatmullRom(*endo, leavesA);
//		ConstructLeavesCatmullRom(*colon, leavesB);
//
//		//GenerateSphereFromLeaves(leavesA, leavesMeshA);
//		//GenerateSphereFromLeaves(leavesB, leavesMeshB);
//
//		Node* rootA = BottomUpBVTree(leavesA);
//		Node* rootB = BottomUpBVTree(leavesB);
//		BVHCollision(rootA, rootB, r);
//		r.CalcCollisionPoints();
//		auto end = std::chrono::high_resolution_clock::now();
//		std::cout << "Collision check time (micro sec): " << std::chrono::duration_cast<std::chrono::microseconds>(end - start).count() << std::endl;
//
//		std::cout << "number of coll points: " << r.linePoints.size() << std::endl;	
//
//		line = new Line(1000, r.linePoints);
//		line->m_model = Eigen::Scaling(Eigen::Vector3f(3,3,3));
//		line->m_colorID = g_colorID;
//		line->m_mvpID = g_mvpID;
//		line->m_color = Eigen::Vector4f(0.0, 0.8, 0.5, 1.0);
//
//		//GenerateSphereFromTree(rootA, spheresA);
//		//GenerateSphereFromTree(rootB, spheresB);
//
//		for (Mesh& sphere : spheresA)
//		{
//			sphere.m_colorID = g_colorID;
//			sphere.m_mvpID = g_mvpID;
//			sphere.m_mvID = g_mvID;
//			sphere.m_normalID = g_normalID;
//			sphere.m_lightID = g_lightID;
//
//			sphere.m_color = Eigen::Vector4f(1,0,0,1);
//			sphere.m_model = Eigen::Scaling(Eigen::Vector3f(3,3,3)) * sphere.m_model;
//			sphere.Buffer();
//		}
//		for (Mesh& sphere : spheresB)
//		{
//			sphere.m_colorID = g_colorID;
//			sphere.m_mvpID = g_mvpID;
//			sphere.m_mvID = g_mvID;
//			sphere.m_normalID = g_normalID;
//			sphere.m_lightID = g_lightID;
//
//			sphere.m_color = Eigen::Vector4f(0,0,1,1);
//			sphere.m_model = Eigen::Scaling(Eigen::Vector3f(3,3,3)) * sphere.m_model;
//			sphere.Buffer();
//		}
//		//for (Mesh& sphere : leavesMeshA)
//		//{
//		//	sphere.m_colorID = g_colorID;
//		//	sphere.m_mvpID = g_mvpID;
//		//	sphere.m_mvID = g_mvID;
//		//	sphere.m_normalID = g_normalID;
//		//	sphere.m_lightID = g_lightID;
//
//		//	sphere.m_color = Eigen::Vector4f(1,0,0,1);
//		//	sphere.Buffer();
//		//}
//		//for (Mesh& sphere : leavesMeshB)
//		//{
//		//	sphere.m_colorID = g_colorID;
//		//	sphere.m_mvpID = g_mvpID;
//		//	sphere.m_mvID = g_mvID;
//		//	sphere.m_normalID = g_normalID;
//		//	sphere.m_lightID = g_lightID;
//
//		//	sphere.m_color = Eigen::Vector4f(0,0,1,1);
//		//	sphere.Buffer();
//		//}
//
//	}
//
//	void Draw(float dt)
//	{
//		AnimateEndoColon1(*endo, *colon, dt, 1000);
//		leavesA.clear();
//		leavesB.clear();
//		r.linePoints.clear();
//		r.map.clear();
//		line->m_vertices.clear();
//		auto start = std::chrono::high_resolution_clock::now();
//		ConstructLeavesCatmullRom(*endo, leavesA);
//		ConstructLeavesCatmullRom(*colon, leavesB);
//		Node* rootA = BottomUpBVTree(leavesA);
//		Node* rootB = BottomUpBVTree(leavesB);
//		BVHCollision(rootA, rootB, r);
//		r.CalcCollisionPoints();
//		auto end = std::chrono::high_resolution_clock::now();
//		std::cout << "Collision check time (micro sec): " << std::chrono::duration_cast<std::chrono::microseconds>(end - start).count() << std::endl;
//
//		line->m_vertices = r.linePoints;
//		line->Buffer();
//		
//		//Line line2(1000, r.linePoints);
//		//line2.m_model = Eigen::Scaling(Eigen::Vector3f(3,3,3));
//		//line2.m_colorID = g_colorID;
//		//line2.m_mvpID = g_mvpID;
//		//line2.m_color = Eigen::Vector4f(0.0, 0.8, 0.5, 1.0);
//		//std::cout << dt << std::endl;
//
//		colon->DrawSpline(g_camera);
//		colon->DrawRod(g_camera);
//		endo->DrawSpline(g_camera);
//		endo->DrawRod(g_camera);
//
//		//colonEndoCollision.Draw(projView);
//		line->Draw(g_camera);
//		//line2.Draw(g_camera);
//
//		//sphere.Draw(g_camera);
//
//		for (Mesh& m : spheresA)
//			m.Draw(g_camera);	
//		//for (Mesh& m : spheresB)
//		//	m.Draw(g_camera);	
//		//for (Mesh& m : leavesMeshA)
//		//	m.Draw(g_camera);	
//		//for (Mesh& m : leavesMeshB)
//		//	m.Draw(g_camera);	
//	}
//
//	void AnimateEndoColon1(CatmullRom& spline1, CatmullRom& spline2, float dt, float speed)
//	{
//		// P 28
//		// 0.4 0.6 0.102696
//		static float time = 0.0f;
//		time += speed * dt;
//		static Eigen::Vector3f d = spline1.m_model * spline1.m_controlPoints[28] * 0.001;
//		spline1.m_controlPoints[28] += d * std::sin(time); 
//		spline1.InterpolateSpline();
//		spline1.BufferSpline();
//		spline1.InterpolateRod();
//		spline1.BufferRod();
//		//std::cout << time << std::endl;
//		//std::cout << spline1.m_controlPoints[28][0] << " " << spline1.m_controlPoints[28][1] << " " << spline1.m_controlPoints[28][2] << std::endl; 
//	}
//};

float f(float x)
{
	 return x*x*x - x*x + 2;
}

float fprime(float x)
{
	return 3*x*x - 2*x;
}


using namespace Eigen;

// Generic functor
template<typename _Scalar, int NX=Dynamic, int NY=Dynamic>
struct Functor
{
  typedef _Scalar Scalar;
  enum {
    InputsAtCompileTime = NX,
    ValuesAtCompileTime = NY
  };
  typedef Matrix<Scalar,InputsAtCompileTime,1> InputType;
  typedef Matrix<Scalar,ValuesAtCompileTime,1> ValueType;
  typedef Matrix<Scalar,ValuesAtCompileTime,InputsAtCompileTime> JacobianType;

  const int m_inputs, m_values;

  Functor() : m_inputs(InputsAtCompileTime), m_values(ValuesAtCompileTime) {}
  Functor(int inputs, int values) : m_inputs(inputs), m_values(values) {}

  int inputs() const { return m_inputs; }
  int values() const { return m_values; }

  // you should define that in the subclass :
	//  void operator() (const InputType& x, ValueType* v, JacobianType* _j=0) const;
};

struct eq1_functor : Functor<double>
{
	eq1_functor(void): Functor<double>(1,1) {}
	int operator()(const VectorXd &x, VectorXd &fvec) const
	{
		//double tmp1, tmp2, tmp3;
		//static const double y[15] = {1.4e-1, 1.8e-1, 2.2e-1, 2.5e-1, 2.9e-1, 3.2e-1, 3.5e-1,
		//    3.9e-1, 3.7e-1, 5.8e-1, 7.3e-1, 9.6e-1, 1.34, 2.1, 4.39};

		fvec[0] = x[0]*x[0]*x[0] - x[0]*x[0] + 2; 
		return 0;
	}

	int df(const VectorXd &x, MatrixXd &fjac) const
	{
		fjac(0) = 3*x[0]*x[0] - 2*x[0];
		return 0;
	}	

	//int df(const VectorXd &x, MatrixXd &fjac) const
	//{
	//	double tmp1, tmp2, tmp3, tmp4;
	//	for (int i = 0; i < values(); i++)
	//	{
	//		tmp1 = i+1;
	//		tmp2 = 16 - i - 1;
	//		tmp3 = (i>=8)? tmp2 : tmp1;
	//		tmp4 = (x[1]*tmp2 + x[2]*tmp3); tmp4 = tmp4*tmp4;
	//		fjac(i,0) = -1;
	//		fjac(i,1) = tmp1*tmp2/tmp4;
	//		fjac(i,2) = tmp1*tmp3/tmp4;
	//	}
	//	return 0;
	//}
};

//struct Example3
//{
//	BilinearSurface testSurface;
//	ShaderManager tessShader;
//
//	Example3()
//	{
//		tessShader.CompileShader("shader/BilinearPatch.vert", GLSLShader::VERTEX); 
//		tessShader.CompileShader("shader/BilinearPatch.frag", GLSLShader::FRAGMENT);
//		tessShader.CompileShader("shader/BilinearPatch.tcs", GLSLShader::TESS_CONTROL);
//		tessShader.CompileShader("shader/BilinearPatch.tes", GLSLShader::TESS_EVALUATION);
//		tessShader.AddAttribute("inVertex");
//		tessShader.AddAttribute("inNormal");
//		tessShader.LinkShaders();
//
//		GLuint mvpID = g_shaderManager.GetUniformLocation("ModelViewProjection");
//		GLuint mvID = g_shaderManager.GetUniformLocation("ModelView");
//		GLuint normalID = g_shaderManager.GetUniformLocation("NormalMatrix");
//		GLuint colorID = g_shaderManager.GetUniformLocation("ObjectColor");
//		GLuint lightID = g_shaderManager.GetUniformLocation("LightPos");	
//
//		testSurface.m_mesh.m_mvpID = mvpID;
//		testSurface.m_mesh.m_mvID = mvID;
//		testSurface.m_mesh.m_normalID = normalID;
//		testSurface.m_mesh.m_colorID = colorID;
//		testSurface.m_mesh.m_lightID = lightID;
//
//		testSurface.m_mesh.m_model = Eigen::Affine3f::Identity();
//		testSurface.m_mesh.m_color = Eigen::Vector4f(1,0,0,1);
//
//		testSurface.m_mesh.m_vertices = {Vertex{Eigen::Vector3f(0,0,0), Eigen::Vector3f(0,0,-1), Eigen::Vector2f(0,0)},
//		Vertex{Eigen::Vector3f(1,0,0.5), Eigen::Vector3f(0,0,-1), Eigen::Vector2f(1,0)},
//		Vertex{Eigen::Vector3f(1,1,-1), Eigen::Vector3f(1,1,-1), Eigen::Vector2f(1,1)},
//		Vertex{Eigen::Vector3f(0,1,0), Eigen::Vector3f(0,1,-1), Eigen::Vector2f(0,1)}};
//
//		testSurface.m_mesh.m_indices = {0,1,2,3};
//
//		testSurface.m_mesh.m_primitiveMode = GL_PATCHES;
//		testSurface.m_mesh.Buffer();
//		glPatchParameteri( GL_PATCH_VERTICES, 4 );
//		
//	}
//
//	void Draw(float dt)
//	{
//		tessShader.Use();
//		//glPatchParameteri( GL_PATCH_VERTICES, 4 );
//		testSurface.Draw(g_camera);
//		tessShader.UnUse();
//	}
//};

//struct Example4
//{
//	RodSurface colon;
//	ShaderManager tessShader;
//	ShaderManager colonFlashlight;
//	ShaderManager* pShader;
//	ShaderManager meshShader;
//
//
//	CatmullRom* endo;
//
//	std::vector<Node*> leavesA, leavesB;
//	std::vector<Mesh> leavesMeshA, leavesMeshB;
//	CollisionResult r;
//	Line* line;
//	std::vector<Mesh> spheres;
//
//	Mesh s;
//
//
//	Example4()
//	{
//		tessShader.CompileShader("shader/BilinearPatch.vert", GLSLShader::VERTEX); 
//		tessShader.CompileShader("shader/BilinearPatch.frag", GLSLShader::FRAGMENT);
//		tessShader.CompileShader("shader/BilinearPatch.tcs", GLSLShader::TESS_CONTROL);
//		tessShader.CompileShader("shader/BilinearPatch.tes", GLSLShader::TESS_EVALUATION);
//		tessShader.AddAttribute("inVertex");
//		tessShader.AddAttribute("inNormal");
//		tessShader.LinkShaders();
//
//		GLuint mvpID = g_shaderManager.GetUniformLocation("ModelViewProjection");
//		GLuint mvID = g_shaderManager.GetUniformLocation("ModelView");
//		GLuint normalID = g_shaderManager.GetUniformLocation("NormalMatrix");
//		GLuint colorID = g_shaderManager.GetUniformLocation("ObjectColor");
//		GLuint lightID = g_shaderManager.GetUniformLocation("LightPos");	
//
//		colon.m_surface.m_mesh.m_mvpID = mvpID;
//		colon.m_surface.m_mesh.m_mvID = mvID;
//		colon.m_surface.m_mesh.m_normalID = normalID;
//		colon.m_surface.m_mesh.m_colorID = colorID;
//		colon.m_surface.m_mesh.m_lightID = lightID;
//
//		colonFlashlight.CompileShader("shader/ColonFlashlight.vert", GLSLShader::VERTEX); 
//		colonFlashlight.CompileShader("shader/ColonFlashlight.frag", GLSLShader::FRAGMENT);
//		colonFlashlight.CompileShader("shader/ColonFlashlight.tcs", GLSLShader::TESS_CONTROL);
//		colonFlashlight.CompileShader("shader/ColonFlashlight.tes", GLSLShader::TESS_EVALUATION);
//		colonFlashlight.AddAttribute("inVertex");
//		colonFlashlight.AddAttribute("inNormal");
//		colonFlashlight.LinkShaders();
//
//
//		meshShader.CompileShader("shader/Object.vert", GLSLShader::VERTEX); 
//		meshShader.CompileShader("shader/Object.frag", GLSLShader::FRAGMENT);
//		meshShader.AddAttribute("inVertex");
//		meshShader.AddAttribute("inNormal");
//		//meshShader.AddAttribute("inTexCoord");
//		meshShader.LinkShaders();
//
//		//pShader = &tessShader;
//
//		//GLuint mvpID = g_shaderManager.GetUniformLocation("ModelViewProjection");
//		//GLuint mvID = g_shaderManager.GetUniformLocation("ModelView");
//		//GLuint normalID = g_shaderManager.GetUniformLocation("NormalMatrix");
//		//GLuint colorID = g_shaderManager.GetUniformLocation("ObjectColor");
//		//GLuint lightID = g_shaderManager.GetUniformLocation("LightPos");	
//
//		//colon.m_surface.m_mesh.m_mvpID = mvpID;
//		//colon.m_surface.m_mesh.m_mvID = mvID;
//		//colon.m_surface.m_mesh.m_normalID = normalID;
//		//colon.m_surface.m_mesh.m_colorID = colorID;
//		//colon.m_surface.m_mesh.m_lightID = lightID;
//
//		//colon.m_surface.m_mesh.m_model = Eigen::Affine3f::Identity();
//		colon.m_surface.m_mesh.m_model = Eigen::Scaling(Eigen::Vector3f(3,3,3));
//		colon.m_surface.m_mesh.m_color = Eigen::Vector4f(0.968, 0.407, 0.490, 1.0);
//
//		LoadControlPoints("splineGLM-lib/spline3Update.txt", colon.m_splineModel.controlPoints);
//		AddFirstAndLastControlPoint(colon.m_splineModel.controlPoints);
//		GenerateControlRadii(0.025f, 0.05f, 32, colon.m_splineModel);
//		colon.m_spline.m_controlPoints = colon.m_splineModel.controlPoints;
//
//		colon.SetRodCircleSegments(32);
//		colon.m_spline.m_alpha = 1.0f;
//		colon.m_spline.m_nSegments = 10;
//
//		//colon.m_spline.InterpolateSpline();
//		//colon.m_spline.m_splinePoints = colon.m_spline.m_controlPoints;
//		//std::cout << colon.m_spline.m_splinePoints.size() << std::endl;
//		colon.GenerateRandomSurface();
//
//		colon.m_surface.m_mesh.m_primitiveMode = GL_PATCHES;
//		//colon.m_surface.m_mesh.Buffer();
//		glPatchParameteri( GL_PATCH_VERTICES, 4 );
//
//		// Set up Endo
//		endo = new CatmullRom({});
//		//std::vector<Eigen::Vector3f> controlPointsEndo;
//		LoadControlPoints("splineGLM-lib/spline3UpdateEndo.txt", endo->m_controlPoints);
//		AddFirstAndLastControlPoint(endo->m_controlPoints);
//		endo->m_colorID = g_colorID;
//		endo->m_mvpID = g_mvpID;
//		endo->m_mvID = g_mvID;
//		endo->m_normalID = g_normalID;
//		endo->m_lightID = g_lightID;
//		endo->m_color = Eigen::Vector4f(0.1, 0.1, 0.1, 1.0);
//		endo->m_radiusRod = 0.01;
//		endo->m_alpha = 1.0;
//		endo->m_nSegments = 10;
//		endo->m_model = Eigen::Scaling(Eigen::Vector3f(3,3,3));
//		endo->InterpolateSpline();
//		endo->BufferSpline();
//		endo->InterpolateRod();
//		endo->BufferRod();
//
//
//		// Collsion det
//		auto start = std::chrono::high_resolution_clock::now();
//		ConstructLeavesCatmullRom(*endo, leavesA);
//		ConstructLeavesCircleSurface(colon, leavesB);
//
//		//std::cout << leavesB.size() << std::endl;
//
//		//GenerateSphereFromLeaves(leavesA, leavesMeshA);
//		//GenerateSphereFromLeaves(leavesB, leavesMeshB);
//
//		//for (Mesh& sphere : leavesMeshB)
//		//{
//		//	sphere.m_color = Eigen::Vector4f(1,0,0,1);
//		//	sphere.m_model = Eigen::Scaling(Eigen::Vector3f(3,3,3)) * sphere.m_model;
//		//	sphere.Buffer();
//		//}
//
//
//		Node* rootA = BottomUpBVTree(leavesA);
//		Node* rootB = BottomUpBVTree(leavesB);
//		BVHCollisionCircleSurface(rootA, rootB, r);
//		r.endoRadius = endo->m_radiusRod;
//		r.CalcCollisionPointsCircle();
//		auto end = std::chrono::high_resolution_clock::now();
//		std::cout << "Collision check time (micro sec): " << std::chrono::duration_cast<std::chrono::microseconds>(end - start).count() << std::endl;
//
//		std::cout << "number of coll points: " << r.linePoints.size() << std::endl;	
//
//		line = new Line(1000, r.linePoints);
//		line->m_model = Eigen::Scaling(Eigen::Vector3f(3,3,3));
//		line->m_colorID = g_colorID;
//		line->m_mvpID = g_mvpID;
//		line->m_color = Eigen::Vector4f(0.0, 0.8, 0.5, 1.0);
//
//
//		//GenerateSphereFromTree(rootB, spheres);
//		//for (Mesh& sphere : spheres)
//		//{
//		//	sphere.m_color = Eigen::Vector4f(1,0,0,1);
//		//	sphere.m_model = Eigen::Scaling(Eigen::Vector3f(3,3,3)) * sphere.m_model;
//		//	sphere.Buffer();
//		//}
//	}
//
//	void Draw(float dt)
//	{
//		if (g_toggle_F)
//		{
//			pShader = &colonFlashlight;
//			pShader->Use();
//
//			Eigen::Matrix4f mvp = g_camera.MVP * colon.m_surface.m_mesh.m_model.matrix();
//			colonFlashlight.SetUniform("ModelViewProjection", mvp);
//			Eigen::Matrix4f modelview = colon.m_surface.m_mesh.m_model.matrix();
//			colonFlashlight.SetUniform("ModelView", modelview);
//			Eigen::Matrix4f normalMatrix = (modelview.inverse()).transpose();
//			colonFlashlight.SetUniform("NormalMatrix", normalMatrix);
//		
//			colonFlashlight.SetUniform("material.ambient", Eigen::Vector3f(0.968, 0.407, 0.490));
//			colonFlashlight.SetUniform("material.diffuse", Eigen::Vector3f(0.968, 0.407, 0.490));
//			colonFlashlight.SetUniform("material.specular", Eigen::Vector3f(0.968, 0.407, 0.490));
//			colonFlashlight.SetUniform("material.shininess", 32.0f);
//
//			colonFlashlight.SetUniform("light.position", g_camera.camera_position);
//			colonFlashlight.SetUniform("light.direction", g_camera.camera_direction);
//			colonFlashlight.SetUniform("light.cutOff", std::cos(degreesToRadians(12.5f)));
//			colonFlashlight.SetUniform("light.outerCutOff", std::cos(degreesToRadians(17.5f)));
//
//			colonFlashlight.SetUniform("light.ambient", Eigen::Vector3f(0.2f, 0.2f, 0.2f));
//			colonFlashlight.SetUniform("light.diffuse", Eigen::Vector3f(0.8f, 0.8f, 0.8f));
//			colonFlashlight.SetUniform("light.specular", Eigen::Vector3f(1.0f, 1.0f, 1.0f));
//
//			colonFlashlight.SetUniform("light.constant", 1.0f);
//			colonFlashlight.SetUniform("light.linear", 0.09f);
//			colonFlashlight.SetUniform("light.quadratic", 0.032f);
//
//			//std::cout << g_camera.camera_position[0] << " " 
//			//					<< g_camera.camera_position[1] << " "
//			//					<< g_camera.camera_position[2] << std::endl;
//			//std::cout << g_camera.camera_direction[0] << " " 
//			//					<< g_camera.camera_direction[1] << " "
//			//					<< g_camera.camera_direction[2] << std::endl;
//		}
//		else
//		{
//			pShader = &tessShader;
//			pShader->Use();
//
//			Eigen::Matrix4f mvp = g_camera.MVP * colon.m_surface.m_mesh.m_model.matrix();
//			tessShader.SetUniform("ModelViewProjection", mvp);
//			Eigen::Matrix4f modelview = g_camera.view * colon.m_surface.m_mesh.m_model.matrix();
//			tessShader.SetUniform("ModelView", modelview);
//			Eigen::Matrix4f normalMatrix = (modelview.inverse()).transpose();
//			tessShader.SetUniform("NormalMatrix", normalMatrix);
//
//			tessShader.SetUniform("ObjectColor", colon.m_surface.m_mesh.m_color);
//
//			Eigen::Vector4f lightPos {10.0, 10.0, 10.0, 1.0};
//			Eigen::Vector4f l = g_camera.view * lightPos;
//			//Eigen::Vector3f lightEye(l[0],l[1],l[2]);
//			Eigen::Vector3f lightEye = Eigen::Vector3f(l[0],l[1],l[2]) / l[3];
//			tessShader.SetUniform("ObjectColor", lightEye);
//		}
//
//		colon.m_surface.Draw(g_camera);
//		pShader->UnUse();
//
//		g_shaderManager.Use();
//
//		endo->DrawSpline(g_camera);
//		endo->DrawRod(g_camera);
//		line->Draw(g_camera);
//
//		g_shaderManager.UnUse();
//
//		meshShader.Use();
//		//for (Mesh& s : leavesMeshB)
//		for (Mesh& s : spheres)
//		{
//			Eigen::Matrix4f mvp = g_camera.MVP * s.m_model.matrix();
//			meshShader.SetUniform("ModelViewProjection", mvp);
//			Eigen::Matrix4f modelview = g_camera.view * s.m_model.matrix();
//			meshShader.SetUniform("ModelView", modelview);
//			Eigen::Matrix4f normalMatrix = (modelview.inverse()).transpose();
//			meshShader.SetUniform("NormalMatrix", normalMatrix);
//			meshShader.SetUniform("ObjectColor", s.m_color);
//			Eigen::Vector4f lightPos {10.0, 10.0, 10.0, 1.0};
//			Eigen::Vector4f l = g_camera.view * lightPos;
//			Eigen::Vector3f lightEye = Eigen::Vector3f(l[0],l[1],l[2]) / l[3];
//			meshShader.SetUniform("ObjectColors", lightEye);
//			s.Draw(g_camera);
//		}
//		meshShader.UnUse();
//
//
//		//g_shaderManager.Use();
//		//Eigen::Matrix4f mvp = g_camera.MVP * s.m_model.matrix();
//		//glUniformMatrix4fv(s.m_mvpID, 1, GL_FALSE, mvp.data());
//		//Eigen::Matrix4f modelview = g_camera.view * s.m_model.matrix();
//		//glUniformMatrix4fv(s.m_mvID, 1, GL_FALSE, modelview.data());
//		//Eigen::Matrix4f normalMatrix = (modelview.inverse()).transpose();
//		//glUniformMatrix4fv(s.m_normalID, 1, GL_FALSE, normalMatrix.data());
//
//		//glUniform4fv(s.m_colorID, 1, s.m_color.data());
//
//		//Eigen::Vector4f lightPos {10.0, 10.0, 10.0, 1.0};
//		//Eigen::Vector4f l = g_camera.view * lightPos;
//		////Eigen::Vector3f lightEye(l[0],l[1],l[2]);
//		//Eigen::Vector3f lightEye = Eigen::Vector3f(l[0],l[1],l[2]) / l[3];
//		//glUniform3fv(s.m_lightID, 1, lightEye.data());
//		//s.Draw(g_camera);
//		//g_shaderManager.UnUse();
//		
//	}
//};


//struct Example5
//{
//	RodSurface colon;
//	ShaderManager tessShader;
//	ShaderManager colonFlashlight;
//	ShaderManager* pShader;
//	ShaderManager meshShader;
//
//
//	CatmullRom* endo;
//
//	std::vector<Node*> leavesA, leavesB;
//	std::vector<Mesh> leavesMeshA, leavesMeshB;
//	CollisionResult r;
//	Line* line;
//	std::vector<Mesh> spheres;
//
//	Mesh s;
//
//
//	Example5()
//	{
//		tessShader.CompileShader("shader/BilinearPatch.vert", GLSLShader::VERTEX); 
//		tessShader.CompileShader("shader/BilinearPatch.frag", GLSLShader::FRAGMENT);
//		tessShader.CompileShader("shader/BilinearPatch.tcs", GLSLShader::TESS_CONTROL);
//		tessShader.CompileShader("shader/BilinearPatch.tes", GLSLShader::TESS_EVALUATION);
//		tessShader.AddAttribute("inVertex");
//		tessShader.AddAttribute("inNormal");
//		tessShader.LinkShaders();
//
//		GLuint mvpID = g_shaderManager.GetUniformLocation("ModelViewProjection");
//		GLuint mvID = g_shaderManager.GetUniformLocation("ModelView");
//		GLuint normalID = g_shaderManager.GetUniformLocation("NormalMatrix");
//		GLuint colorID = g_shaderManager.GetUniformLocation("ObjectColor");
//		GLuint lightID = g_shaderManager.GetUniformLocation("LightPos");	
//
//		colon.m_surface.m_mesh.m_mvpID = mvpID;
//		colon.m_surface.m_mesh.m_mvID = mvID;
//		colon.m_surface.m_mesh.m_normalID = normalID;
//		colon.m_surface.m_mesh.m_colorID = colorID;
//		colon.m_surface.m_mesh.m_lightID = lightID;
//
//		colonFlashlight.CompileShader("shader/ColonFlashlight.vert", GLSLShader::VERTEX); 
//		colonFlashlight.CompileShader("shader/ColonFlashlight.frag", GLSLShader::FRAGMENT);
//		colonFlashlight.CompileShader("shader/ColonFlashlight.tcs", GLSLShader::TESS_CONTROL);
//		colonFlashlight.CompileShader("shader/ColonFlashlight.tes", GLSLShader::TESS_EVALUATION);
//		colonFlashlight.AddAttribute("inVertex");
//		colonFlashlight.AddAttribute("inNormal");
//		colonFlashlight.LinkShaders();
//
//
//		meshShader.CompileShader("shader/Object.vert", GLSLShader::VERTEX); 
//		meshShader.CompileShader("shader/Object.frag", GLSLShader::FRAGMENT);
//		meshShader.AddAttribute("inVertex");
//		meshShader.AddAttribute("inNormal");
//		//meshShader.AddAttribute("inTexCoord");
//		meshShader.LinkShaders();
//
//		//pShader = &tessShader;
//
//		//GLuint mvpID = g_shaderManager.GetUniformLocation("ModelViewProjection");
//		//GLuint mvID = g_shaderManager.GetUniformLocation("ModelView");
//		//GLuint normalID = g_shaderManager.GetUniformLocation("NormalMatrix");
//		//GLuint colorID = g_shaderManager.GetUniformLocation("ObjectColor");
//		//GLuint lightID = g_shaderManager.GetUniformLocation("LightPos");	
//
//		//colon.m_surface.m_mesh.m_mvpID = mvpID;
//		//colon.m_surface.m_mesh.m_mvID = mvID;
//		//colon.m_surface.m_mesh.m_normalID = normalID;
//		//colon.m_surface.m_mesh.m_colorID = colorID;
//		//colon.m_surface.m_mesh.m_lightID = lightID;
//
//		//colon.m_surface.m_mesh.m_model = Eigen::Affine3f::Identity();
//		colon.m_surface.m_mesh.m_model = Eigen::Scaling(Eigen::Vector3f(3,3,3));
//		colon.m_surface.m_mesh.m_color = Eigen::Vector4f(0.968, 0.407, 0.490, 1.0);
//
//		LoadControlPoints("splineGLM-lib/spline3Update.txt", colon.m_splineModel.controlPoints);
//		AddFirstAndLastControlPoint(colon.m_splineModel.controlPoints);
//		GenerateControlRadiiXY(0.025f, 0.05f, 32, colon.m_splineModel);
//		colon.m_spline.m_controlPoints = colon.m_splineModel.controlPoints;
//
//		colon.SetRodCircleSegments(32);
//		colon.m_spline.m_alpha = 1.0f;
//		colon.m_spline.m_nSegments = 10;
//
//		//colon.m_spline.InterpolateSpline();
//		//colon.m_spline.m_splinePoints = colon.m_spline.m_controlPoints;
//		//std::cout << colon.m_spline.m_splinePoints.size() << std::endl;
//		colon.GenerateRandomSurface();
//
//		colon.m_surface.m_mesh.m_primitiveMode = GL_PATCHES;
//		//colon.m_surface.m_mesh.Buffer();
//		glPatchParameteri( GL_PATCH_VERTICES, 4 );
//
//		// Set up Endo
//		endo = new CatmullRom({});
//		//std::vector<Eigen::Vector3f> controlPointsEndo;
//		LoadControlPoints("splineGLM-lib/spline3UpdateEndo.txt", endo->m_controlPoints);
//		AddFirstAndLastControlPoint(endo->m_controlPoints);
//		endo->m_colorID = g_colorID;
//		endo->m_mvpID = g_mvpID;
//		endo->m_mvID = g_mvID;
//		endo->m_normalID = g_normalID;
//		endo->m_lightID = g_lightID;
//		endo->m_color = Eigen::Vector4f(0.1, 0.1, 0.1, 1.0);
//		endo->m_radiusRod = 0.01;
//		endo->m_alpha = 1.0;
//		endo->m_nSegments = 10;
//		endo->m_model = Eigen::Scaling(Eigen::Vector3f(3,3,3));
//		endo->InterpolateSpline();
//		endo->BufferSpline();
//		endo->InterpolateRod();
//		endo->BufferRod();
//
//
//		// Collsion det
//		auto start = std::chrono::high_resolution_clock::now();
//		ConstructLeavesCatmullRom(*endo, leavesA);
//		ConstructLeavesBilinearSurface(colon, leavesB);
//
//		//std::cout << leavesB.size() << std::endl;
//
//		//GenerateSphereFromLeaves(leavesA, leavesMeshA);
//		//GenerateSphereFromLeaves(leavesB, leavesMeshB);
//
//		//for (Mesh& sphere : leavesMeshB)
//		//{
//		//	sphere.m_color = Eigen::Vector4f(1,0,0,1);
//		//	sphere.m_model = Eigen::Scaling(Eigen::Vector3f(3,3,3)) * sphere.m_model;
//		//	sphere.Buffer();
//		//}
//
//
//		Node* rootA = BottomUpBVTree(leavesA);
//		Node* rootB = BottomUpBVTree(leavesB);
//		BVHCollisionBilinearSurface(rootA, rootB, r);
//		r.endoRadius = endo->m_radiusRod;
//		r.CalcCollisionPointsBilinear();
//		auto end = std::chrono::high_resolution_clock::now();
//		std::cout << "Collision check time (micro sec): " << std::chrono::duration_cast<std::chrono::microseconds>(end - start).count() << std::endl;
//
//		std::cout << "number of coll points: " << r.linePoints.size() << std::endl;	
//
//		line = new Line(1000, r.linePoints);
//		line->m_model = Eigen::Scaling(Eigen::Vector3f(3,3,3));
//		line->m_colorID = g_colorID;
//		line->m_mvpID = g_mvpID;
//		line->m_color = Eigen::Vector4f(0.0, 0.8, 0.5, 1.0);
//
//
//		//GenerateSphereFromTree(rootB, spheres);
//		//for (Mesh& sphere : spheres)
//		//{
//		//	sphere.m_color = Eigen::Vector4f(1,0,0,1);
//		//	sphere.m_model = Eigen::Scaling(Eigen::Vector3f(3,3,3)) * sphere.m_model;
//		//	sphere.Buffer();
//		//}
//	}
//
//	void Draw(float dt)
//	{
//		if (g_toggle_F)
//		{
//			pShader = &colonFlashlight;
//			pShader->Use();
//
//			Eigen::Matrix4f mvp = g_camera.MVP * colon.m_surface.m_mesh.m_model.matrix();
//			colonFlashlight.SetUniform("ModelViewProjection", mvp);
//			Eigen::Matrix4f modelview = colon.m_surface.m_mesh.m_model.matrix();
//			colonFlashlight.SetUniform("ModelView", modelview);
//			Eigen::Matrix4f normalMatrix = (modelview.inverse()).transpose();
//			colonFlashlight.SetUniform("NormalMatrix", normalMatrix);
//		
//			colonFlashlight.SetUniform("material.ambient", Eigen::Vector3f(0.968, 0.407, 0.490));
//			colonFlashlight.SetUniform("material.diffuse", Eigen::Vector3f(0.968, 0.407, 0.490));
//			colonFlashlight.SetUniform("material.specular", Eigen::Vector3f(0.968, 0.407, 0.490));
//			colonFlashlight.SetUniform("material.shininess", 32.0f);
//
//			colonFlashlight.SetUniform("light.position", g_camera.camera_position);
//			colonFlashlight.SetUniform("light.direction", g_camera.camera_direction);
//			colonFlashlight.SetUniform("light.cutOff", std::cos(degreesToRadians(12.5f)));
//			colonFlashlight.SetUniform("light.outerCutOff", std::cos(degreesToRadians(17.5f)));
//
//			colonFlashlight.SetUniform("light.ambient", Eigen::Vector3f(0.2f, 0.2f, 0.2f));
//			colonFlashlight.SetUniform("light.diffuse", Eigen::Vector3f(0.8f, 0.8f, 0.8f));
//			colonFlashlight.SetUniform("light.specular", Eigen::Vector3f(1.0f, 1.0f, 1.0f));
//
//			colonFlashlight.SetUniform("light.constant", 1.0f);
//			colonFlashlight.SetUniform("light.linear", 0.09f);
//			colonFlashlight.SetUniform("light.quadratic", 0.032f);
//
//			//std::cout << g_camera.camera_position[0] << " " 
//			//					<< g_camera.camera_position[1] << " "
//			//					<< g_camera.camera_position[2] << std::endl;
//			//std::cout << g_camera.camera_direction[0] << " " 
//			//					<< g_camera.camera_direction[1] << " "
//			//					<< g_camera.camera_direction[2] << std::endl;
//		}
//		else
//		{
//			pShader = &tessShader;
//			pShader->Use();
//
//			Eigen::Matrix4f mvp = g_camera.MVP * colon.m_surface.m_mesh.m_model.matrix();
//			tessShader.SetUniform("ModelViewProjection", mvp);
//			Eigen::Matrix4f modelview = g_camera.view * colon.m_surface.m_mesh.m_model.matrix();
//			tessShader.SetUniform("ModelView", modelview);
//			Eigen::Matrix4f normalMatrix = (modelview.inverse()).transpose();
//			tessShader.SetUniform("NormalMatrix", normalMatrix);
//
//			tessShader.SetUniform("ObjectColor", colon.m_surface.m_mesh.m_color);
//
//			Eigen::Vector4f lightPos {10.0, 10.0, 10.0, 1.0};
//			Eigen::Vector4f l = g_camera.view * lightPos;
//			//Eigen::Vector3f lightEye(l[0],l[1],l[2]);
//			Eigen::Vector3f lightEye = Eigen::Vector3f(l[0],l[1],l[2]) / l[3];
//			tessShader.SetUniform("ObjectColor", lightEye);
//		}
//
//		colon.m_surface.Draw(g_camera);
//		pShader->UnUse();
//
//		g_shaderManager.Use();
//
//		endo->DrawSpline(g_camera);
//		endo->DrawRod(g_camera);
//		line->Draw(g_camera);
//
//		g_shaderManager.UnUse();
//
//		meshShader.Use();
//		//for (Mesh& s : leavesMeshB)
//		for (Mesh& s : spheres)
//		{
//			Eigen::Matrix4f mvp = g_camera.MVP * s.m_model.matrix();
//			meshShader.SetUniform("ModelViewProjection", mvp);
//			Eigen::Matrix4f modelview = g_camera.view * s.m_model.matrix();
//			meshShader.SetUniform("ModelView", modelview);
//			Eigen::Matrix4f normalMatrix = (modelview.inverse()).transpose();
//			meshShader.SetUniform("NormalMatrix", normalMatrix);
//			meshShader.SetUniform("ObjectColor", s.m_color);
//			Eigen::Vector4f lightPos {10.0, 10.0, 10.0, 1.0};
//			Eigen::Vector4f l = g_camera.view * lightPos;
//			Eigen::Vector3f lightEye = Eigen::Vector3f(l[0],l[1],l[2]) / l[3];
//			meshShader.SetUniform("ObjectColors", lightEye);
//			s.Draw(g_camera);
//		}
//		meshShader.UnUse();
//
//
//		//g_shaderManager.Use();
//		//Eigen::Matrix4f mvp = g_camera.MVP * s.m_model.matrix();
//		//glUniformMatrix4fv(s.m_mvpID, 1, GL_FALSE, mvp.data());
//		//Eigen::Matrix4f modelview = g_camera.view * s.m_model.matrix();
//		//glUniformMatrix4fv(s.m_mvID, 1, GL_FALSE, modelview.data());
//		//Eigen::Matrix4f normalMatrix = (modelview.inverse()).transpose();
//		//glUniformMatrix4fv(s.m_normalID, 1, GL_FALSE, normalMatrix.data());
//
//		//glUniform4fv(s.m_colorID, 1, s.m_color.data());
//
//		//Eigen::Vector4f lightPos {10.0, 10.0, 10.0, 1.0};
//		//Eigen::Vector4f l = g_camera.view * lightPos;
//		////Eigen::Vector3f lightEye(l[0],l[1],l[2]);
//		//Eigen::Vector3f lightEye = Eigen::Vector3f(l[0],l[1],l[2]) / l[3];
//		//glUniform3fv(s.m_lightID, 1, lightEye.data());
//		//s.Draw(g_camera);
//		//g_shaderManager.UnUse();
//		
//	}
//};


//struct Example6
//{
//	RodSurfaceV6 colon;
//	ShaderManager tessShader;
//	ShaderManager colonFlashlight;
//	ShaderManager* pShader;
//	ShaderManager meshShader;
//
//
//	RodSurfaceV6 endo;
//
//	std::vector<NodeV6*> leavesA, leavesB;
//	std::vector<Mesh> leavesMeshA, leavesMeshB;
//	CollisionResult r;
//	Line* line;
//	std::vector<Mesh> spheres;
//
//	Mesh s;
//
//
//
//	Example6()
//	{
//		tessShader.CompileShader("shader/BilinearPatch.vert", GLSLShader::VERTEX); 
//		tessShader.CompileShader("shader/BilinearPatch.frag", GLSLShader::FRAGMENT);
//		tessShader.CompileShader("shader/BilinearPatch.tcs", GLSLShader::TESS_CONTROL);
//		tessShader.CompileShader("shader/BilinearPatch.tes", GLSLShader::TESS_EVALUATION);
//		tessShader.AddAttribute("inVertex");
//		tessShader.AddAttribute("inNormal");
//		tessShader.LinkShaders();
//
//
//		colonFlashlight.CompileShader("shader/ColonFlashlight.vert", GLSLShader::VERTEX); 
//		colonFlashlight.CompileShader("shader/ColonFlashlight.frag", GLSLShader::FRAGMENT);
//		colonFlashlight.CompileShader("shader/ColonFlashlight.tcs", GLSLShader::TESS_CONTROL);
//		colonFlashlight.CompileShader("shader/ColonFlashlight.tes", GLSLShader::TESS_EVALUATION);
//		colonFlashlight.AddAttribute("inVertex");
//		colonFlashlight.AddAttribute("inNormal");
//		colonFlashlight.LinkShaders();
//
//
//		meshShader.CompileShader("shader/Object.vert", GLSLShader::VERTEX); 
//		meshShader.CompileShader("shader/Object.frag", GLSLShader::FRAGMENT);
//		meshShader.AddAttribute("inVertex");
//		meshShader.AddAttribute("inNormal");
//		//meshShader.AddAttribute("inTexCoord");
//		meshShader.LinkShaders();
//
//		Eigen::Affine3f model;
//		model = Eigen::AngleAxisf(M_PI, Vector3f::UnitY()) * Eigen::AngleAxisf(-0.5f*M_PI, Vector3f::UnitX());
//		model = model * Eigen::Scaling(Eigen::Vector3f(7,7,7));
//		colon.m_surface.m_mesh.m_model = model;
//		colon.m_surface.m_mesh.m_color = Eigen::Vector4f(0.968, 0.407, 0.490, 1.0);
//		
//		LoadSplineModel("VolumetricSpline.txt", colon.m_splineModel);
//		colon.GenerateSurface();
//
//		colon.m_surface.m_mesh.m_primitiveMode = GL_PATCHES;
//		glPatchParameteri( GL_PATCH_VERTICES, 4 );
//
//		// Set up Endo
//		endo.m_surface.m_mesh.m_model = model;
//		endo.m_surface.m_mesh.m_color = Eigen::Vector4f(0.1, 0.1, 0.1, 1.0);
//		endo.m_uniformRadius = 0.005f;
//		
//		LoadSplineModel("VolumetricSpline.txt", endo.m_splineModel);
//		TransformSplineModelToUniformRadius(endo.m_splineModel, endo.m_uniformRadius);
//
//		endo.GenerateSurface();
//		endo.m_surface.m_mesh.m_primitiveMode = GL_PATCHES;
//
//		//// Collsion det
//		auto start = std::chrono::high_resolution_clock::now();
//		ConstructLeavesBilinearSurfaceV6(endo, leavesA);
//		ConstructLeavesBilinearSurfaceV6(colon, leavesB);
//
//		//std::cout << leavesB.size() << std::endl;
//
//		//GenerateSphereFromLeavesV6(leavesA, leavesMeshA);
//		GenerateSphereFromLeavesV6(leavesB, spheres);
//
//		for (Mesh& sphere : spheres)
//		{
//			sphere.m_color = Eigen::Vector4f(1,0,0,1);
//			sphere.m_model = model * sphere.m_model;
//			sphere.Buffer();
//		}
//
//
//		NodeV6* rootA = BottomUpBVTreeV6(leavesA);
//		NodeV6* rootB = BottomUpBVTreeV6(leavesB);
//		BVHCollisionBilinearSurfaceV6(rootA, rootB, r);
//		r.endoRadius = endo.m_uniformRadius;
//		r.CalcCollisionPointsBilinear();
//		auto end = std::chrono::high_resolution_clock::now();
//		std::cout << "Collision check time (micro sec): " << std::chrono::duration_cast<std::chrono::microseconds>(end - start).count() << std::endl;
//
//		std::cout << "number of coll points: " << r.linePoints.size() << std::endl;	
//
//		line = new Line(1000, r.linePoints);
//		line->m_model = model;
//		line->m_colorID = g_colorID;
//		line->m_mvpID = g_mvpID;
//		line->m_color = Eigen::Vector4f(0.0, 0.8, 0.5, 1.0);
//
//
//		//GenerateSphereFromTreeV6(rootB, spheres);
//		//for (Mesh& sphere : spheres)
//		//{
//		//	sphere.m_color = Eigen::Vector4f(1,0,0,1);
//		//	sphere.m_model = model * sphere.m_model;
//		//	sphere.Buffer();
//		//}
//
//		AABB aabb;
//		aabb.min = Eigen::Vector3f(0,0,-1);
//		aabb.max = Eigen::Vector3f(1,1,0);
//		GenerateAABBMesh(s, aabb);
//		s.m_color = Eigen::Vector4f(1,0,0,1);
//		s.Buffer();
//	}
//
//	void Draw(float dt)
//	{
//		if (g_toggle_F)
//		{
//			pShader = &colonFlashlight;
//			pShader->Use();
//
//			Eigen::Matrix4f mvp = g_camera.MVP * colon.m_surface.m_mesh.m_model.matrix();
//			colonFlashlight.SetUniform("ModelViewProjection", mvp);
//			Eigen::Matrix4f modelview = colon.m_surface.m_mesh.m_model.matrix();
//			colonFlashlight.SetUniform("ModelView", modelview);
//			Eigen::Matrix4f normalMatrix = (modelview.inverse()).transpose();
//			colonFlashlight.SetUniform("NormalMatrix", normalMatrix);
//		
//			colonFlashlight.SetUniform("material.ambient", Eigen::Vector3f(0.968, 0.407, 0.490));
//			colonFlashlight.SetUniform("material.diffuse", Eigen::Vector3f(0.968, 0.407, 0.490));
//			colonFlashlight.SetUniform("material.specular", Eigen::Vector3f(0.968, 0.407, 0.490));
//			colonFlashlight.SetUniform("material.shininess", 32.0f);
//
//			colonFlashlight.SetUniform("light.position", g_camera.camera_position);
//			colonFlashlight.SetUniform("light.direction", g_camera.camera_direction);
//			colonFlashlight.SetUniform("light.cutOff", std::cos(degreesToRadians(12.5f)));
//			colonFlashlight.SetUniform("light.outerCutOff", std::cos(degreesToRadians(17.5f)));
//
//			colonFlashlight.SetUniform("light.ambient", Eigen::Vector3f(0.2f, 0.2f, 0.2f));
//			colonFlashlight.SetUniform("light.diffuse", Eigen::Vector3f(0.8f, 0.8f, 0.8f));
//			colonFlashlight.SetUniform("light.specular", Eigen::Vector3f(1.0f, 1.0f, 1.0f));
//
//			colonFlashlight.SetUniform("light.constant", 1.0f);
//			colonFlashlight.SetUniform("light.linear", 0.09f);
//			colonFlashlight.SetUniform("light.quadratic", 0.032f);
//
//			//std::cout << g_camera.camera_position[0] << " " 
//			//					<< g_camera.camera_position[1] << " "
//			//					<< g_camera.camera_position[2] << std::endl;
//			//std::cout << g_camera.camera_direction[0] << " " 
//			//					<< g_camera.camera_direction[1] << " "
//			//					<< g_camera.camera_direction[2] << std::endl;
//			colon.m_surface.Draw(g_camera);
//			pShader->UnUse();
//		}
//		else
//		{
//			pShader = &tessShader;
//			pShader->Use();
//
//			Eigen::Matrix4f mvp = g_camera.MVP * colon.m_surface.m_mesh.m_model.matrix();
//			tessShader.SetUniform("ModelViewProjection", mvp);
//			Eigen::Matrix4f modelview = g_camera.view * colon.m_surface.m_mesh.m_model.matrix();
//			tessShader.SetUniform("ModelView", modelview);
//			Eigen::Matrix4f normalMatrix = (modelview.inverse()).transpose();
//			tessShader.SetUniform("NormalMatrix", normalMatrix);
//
//			tessShader.SetUniform("ObjectColor", colon.m_surface.m_mesh.m_color);
//
//			Eigen::Vector4f lightPos {10.0, 10.0, 10.0, 1.0};
//			Eigen::Vector4f l = g_camera.view * lightPos;
//			//Eigen::Vector3f lightEye(l[0],l[1],l[2]);
//			Eigen::Vector3f lightEye = Eigen::Vector3f(l[0],l[1],l[2]) / l[3];
//			tessShader.SetUniform("ObjectColor", lightEye);
//
//			colon.m_surface.Draw(g_camera);
//
//			mvp = g_camera.MVP * endo.m_surface.m_mesh.m_model.matrix();
//			tessShader.SetUniform("ModelViewProjection", mvp);
//			modelview = g_camera.view * endo.m_surface.m_mesh.m_model.matrix();
//			tessShader.SetUniform("ModelView", modelview);
//			normalMatrix = (modelview.inverse()).transpose();
//			tessShader.SetUniform("NormalMatrix", normalMatrix);
//
//			tessShader.SetUniform("ObjectColor", endo.m_surface.m_mesh.m_color);
//
//			//lightPos {10.0, 10.0, 10.0, 1.0};
//			l = g_camera.view * lightPos;
//			//Eigen::Vector3f lightEye(l[0],l[1],l[2]);
//			lightEye = Eigen::Vector3f(l[0],l[1],l[2]) / l[3];
//			tessShader.SetUniform("ObjectColor", lightEye);
//
//			endo.m_surface.Draw(g_camera);
//
//			pShader->UnUse();
//		}
//
//
//		g_shaderManager.Use();
//
//		//endo->DrawSpline(g_camera);
//		//endo->DrawRod(g_camera);
//		line->Draw(g_camera);
//
//		g_shaderManager.UnUse();
//
//		meshShader.Use();
//		//for (Mesh& s : leavesMeshB)
//		for (Mesh& s : spheres)
//		{
//			Eigen::Matrix4f mvp = g_camera.MVP * s.m_model.matrix();
//			meshShader.SetUniform("ModelViewProjection", mvp);
//			Eigen::Matrix4f modelview = g_camera.view * s.m_model.matrix();
//			meshShader.SetUniform("ModelView", modelview);
//			Eigen::Matrix4f normalMatrix = (modelview.inverse()).transpose();
//			meshShader.SetUniform("NormalMatrix", normalMatrix);
//			meshShader.SetUniform("ObjectColor", s.m_color);
//			Eigen::Vector4f lightPos {10.0, 10.0, 10.0, 1.0};
//			Eigen::Vector4f l = g_camera.view * lightPos;
//			Eigen::Vector3f lightEye = Eigen::Vector3f(l[0],l[1],l[2]) / l[3];
//			meshShader.SetUniform("ObjectColors", lightEye);
//			s.Draw(g_camera);
//		}
//			Eigen::Matrix4f mvp = g_camera.MVP * s.m_model.matrix();
//			meshShader.SetUniform("ModelViewProjection", mvp);
//			Eigen::Matrix4f modelview = g_camera.view * s.m_model.matrix();
//			meshShader.SetUniform("ModelView", modelview);
//			Eigen::Matrix4f normalMatrix = (modelview.inverse()).transpose();
//			meshShader.SetUniform("NormalMatrix", normalMatrix);
//			meshShader.SetUniform("ObjectColor", s.m_color);
//			Eigen::Vector4f lightPos {10.0, 10.0, 10.0, 1.0};
//			Eigen::Vector4f l = g_camera.view * lightPos;
//			Eigen::Vector3f lightEye = Eigen::Vector3f(l[0],l[1],l[2]) / l[3];
//			meshShader.SetUniform("ObjectColors", lightEye);
//			s.Draw(g_camera);
//		meshShader.UnUse();
//
//
//		//g_shaderManager.Use();
//		//Eigen::Matrix4f mvp = g_camera.MVP * s.m_model.matrix();
//		//glUniformMatrix4fv(s.m_mvpID, 1, GL_FALSE, mvp.data());
//		//Eigen::Matrix4f modelview = g_camera.view * s.m_model.matrix();
//		//glUniformMatrix4fv(s.m_mvID, 1, GL_FALSE, modelview.data());
//		//Eigen::Matrix4f normalMatrix = (modelview.inverse()).transpose();
//		//glUniformMatrix4fv(s.m_normalID, 1, GL_FALSE, normalMatrix.data());
//
//		//glUniform4fv(s.m_colorID, 1, s.m_color.data());
//
//		//Eigen::Vector4f lightPos {10.0, 10.0, 10.0, 1.0};
//		//Eigen::Vector4f l = g_camera.view * lightPos;
//		////Eigen::Vector3f lightEye(l[0],l[1],l[2]);
//		//Eigen::Vector3f lightEye = Eigen::Vector3f(l[0],l[1],l[2]) / l[3];
//		//glUniform3fv(s.m_lightID, 1, lightEye.data());
//		//s.Draw(g_camera);
//		//g_shaderManager.UnUse();
//		
//	}
//};


struct Example7
{
	RodSurfaceV6 colon;
	ShaderManager tessShader;
	ShaderManager colonFlashlight;
	ShaderManager* pShader;
	ShaderManager meshShader;


	RodSurfaceV6 endo;

	std::vector<NodeV7*> leavesA, leavesB;
	std::vector<Mesh> leavesMeshA, leavesMeshB;
	CollisionResult r;
	Line* line;
	std::vector<Mesh> spheres;

	Mesh s;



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
		model = Eigen::AngleAxisf(M_PI, Vector3f::UnitY()) * Eigen::AngleAxisf(-0.5f*M_PI, Vector3f::UnitX());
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
		auto start = std::chrono::high_resolution_clock::now();
		ConstructLeavesBilinearSurfaceV7(endo.m_splineModel, leavesA);
		ConstructLeavesBilinearSurfaceV7(colon.m_splineModel, leavesB);

		//std::cout << leavesB.size() << std::endl;

		//GenerateSphereFromLeavesV6(leavesA, leavesMeshA);
		//GenerateAABBFromLeavesV7(leavesA, spheres);

		//for (Mesh& sphere : spheres)
		//{
		//	sphere.m_color = Eigen::Vector4f(1,0,0,1);
		//	sphere.m_model = model * sphere.m_model;
		//	sphere.Buffer();
		//}

		NodeV7* rootA = BottomUpBVTreeV7(leavesA);
		NodeV7* rootB = BottomUpBVTreeV7(leavesB);
		
		//r.SetLeavesEndo(leavesA);
		// Single thread
		BVHCollisionBilinearSurfaceV7(rootA, rootB, r);
		//BVHCollisionBilinearSurfaceParallelV7(rootA, rootB, r);
		//r.DistPairsSampleInParallel();

		r.endoRadius = endo.m_splineModel.uniformRadius;
		r.CalcCollisionPointsBilinear();
		auto end = std::chrono::high_resolution_clock::now();
		std::cout << "Collision check time (micro sec): " << std::chrono::duration_cast<std::chrono::microseconds>(end - start).count() << std::endl;

		std::cout << "number of coll points: " << r.linePoints.size() << std::endl;	

		line = new Line(1000, r.linePoints);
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
	}

	void Draw(float dt)
	{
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

			//std::cout << g_camera.camera_position[0] << " " 
			//					<< g_camera.camera_position[1] << " "
			//					<< g_camera.camera_position[2] << std::endl;
			//std::cout << g_camera.camera_direction[0] << " " 
			//					<< g_camera.camera_direction[1] << " "
			//					<< g_camera.camera_direction[2] << std::endl;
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

		//endo->DrawSpline(g_camera);
		//endo->DrawRod(g_camera);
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


		//g_shaderManager.Use();
		//Eigen::Matrix4f mvp = g_camera.MVP * s.m_model.matrix();
		//glUniformMatrix4fv(s.m_mvpID, 1, GL_FALSE, mvp.data());
		//Eigen::Matrix4f modelview = g_camera.view * s.m_model.matrix();
		//glUniformMatrix4fv(s.m_mvID, 1, GL_FALSE, modelview.data());
		//Eigen::Matrix4f normalMatrix = (modelview.inverse()).transpose();
		//glUniformMatrix4fv(s.m_normalID, 1, GL_FALSE, normalMatrix.data());

		//glUniform4fv(s.m_colorID, 1, s.m_color.data());

		//Eigen::Vector4f lightPos {10.0, 10.0, 10.0, 1.0};
		//Eigen::Vector4f l = g_camera.view * lightPos;
		////Eigen::Vector3f lightEye(l[0],l[1],l[2]);
		//Eigen::Vector3f lightEye = Eigen::Vector3f(l[0],l[1],l[2]) / l[3];
		//glUniform3fv(s.m_lightID, 1, lightEye.data());
		//s.Draw(g_camera);
		//g_shaderManager.UnUse();
		
	}
};


int main(int argc, char *argv[])
{
  using namespace std;

	//NewtonSolver<float> eq(f,fprime, 0.001);
	//std::cout << "Solved root x=" << eq.Solve(20.0) << std::endl;

	//Eigen::VectorXd x(1);
	//x.setConstant(20);
	//eq1_functor eq1;
	//Eigen::NumericalDiff<eq1_functor> numDiff(eq1);
  //Eigen::LevenbergMarquardt<Eigen::NumericalDiff<eq1_functor>> lm(numDiff);
  //int info = lm.minimize(x);
  //Eigen::HybridNonLinearSolver<eq1_functor> lm(eq1);
  //lm.parameters.maxfev = 10000;
  //lm.parameters.xtol = 1.0e-10;
  //int info = lm.solveNumericalDiff(x);
  //int info = lm.solve(x);
	//std::cout << "Info: " << info << std::endl;
	//for (int i=0;i<info;i++)
	//{
	//	std::cout << "x: " << x[i] << std::endl;
	//	std::cout << "y: " << lm.fvec[i] << std::endl;
	//}

	//std::exit(0);
	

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

	//g_shaderManager.CompileShaders("shader/Object.vert", "shader/Object.frag");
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
	
	//Example2 example2;
	//Example3 example3;
	//Example4 example4;
	//Example5 example5;
	//Example6 example6;
	Example7 example7;
	
	//Mesh s;
	//s.m_vertices = { {Eigen::Vector3f(0,0,0), Eigen::Vector3f(0,0,1), Eigen::Vector2f(0,0)},
	//	{	Eigen::Vector3f(1,0,0), Eigen::Vector3f(0,0,1), Eigen::Vector2f(0.5,0)},
	//	{	Eigen::Vector3f(0.5,0.5,0), Eigen::Vector3f(0,0,1), Eigen::Vector2f(0.5,0.5)} };
	//s.m_indices = {0,1,2};
	////GenerateSphereMesh(s, 2.0f, 20, 20);
	//s.m_colorID = g_colorID;
	//s.m_mvpID = g_mvpID;
	//s.m_mvID = g_mvID;
	//s.m_normalID = g_normalID;
	//s.m_lightID = g_lightID;

	//s.m_model = Eigen::Affine3f::Identity();
	//s.m_color = Eigen::Vector4f(1,0,0,1);
	//s.Buffer();

	float dt = 0.0f;
  // Main display routine
  while (!glfwWindowShouldClose(window))
  {
    double tic = glfwGetTime();
    // clear screen and set viewport
    glClearColor(0.9, 0.9, 0.9, 0.);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		
		processInput(window);

		g_camera.Update();
		//g_shaderManager.Use();

		Eigen::Matrix4f projView = g_camera.MVP;

		//curve1.DrawSpline(g_camera);
		//curve1.DrawRod(g_camera);
		//curve2.DrawSpline(g_camera);
		//curve2.DrawRod(g_camera);
		//curveCollision.Draw(projView);
		
		//example2.Draw(dt);
		//example3.Draw(dt);
		//example4.Draw(dt);
		//example5.Draw(dt);
		//example6.Draw(dt);
		example7.Draw(dt);


		//Eigen::Matrix4f mvp = g_camera.MVP * s.m_model.matrix();
		//glUniformMatrix4fv(s.m_mvpID, 1, GL_FALSE, mvp.data());
		//Eigen::Matrix4f modelview = g_camera.view * s.m_model.matrix();
		//glUniformMatrix4fv(s.m_mvID, 1, GL_FALSE, modelview.data());
		//Eigen::Matrix4f normalMatrix = (modelview.inverse()).transpose();
		//glUniformMatrix4fv(s.m_normalID, 1, GL_FALSE, normalMatrix.data());

		//glUniform4fv(s.m_colorID, 1, s.m_color.data());

		//Eigen::Vector4f lightPos {10.0, 10.0, 10.0, 1.0};
		//Eigen::Vector4f l = g_camera.view * lightPos;
		////Eigen::Vector3f lightEye(l[0],l[1],l[2]);
		//Eigen::Vector3f lightEye = Eigen::Vector3f(l[0],l[1],l[2]) / l[3];
		//glUniform3fv(s.m_lightID, 1, lightEye.data());
		//s.Draw(g_camera);

		//g_shaderManager.UnUse();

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
  }
  glfwDestroyWindow(window);
  glfwTerminate();
  return EXIT_SUCCESS;
}

