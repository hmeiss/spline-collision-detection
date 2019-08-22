/*
camera.h
OpenGL Camera Code
Capable of 2 modes, orthogonal, and free
Quaternion camera code adapted from: http://hamelot.co.uk/visualization/opengl-camera/
Written by Hammad Mazhar
*/
#ifndef CAMERA_H
#define CAMERA_H

//#ifdef __APPLE__
//#include <GLUT/glut.h>
//#else
//#ifndef NDEBUG
//#define NDEBUG 1
//#endif
//#include <GL/freeglut.h>
//#endif
//
//#define GLM_ENABLE_EXPERIMENTAL 0
//
//#include <glm/glm.hpp>
//#include <glm/gtx/transform.hpp>
//#include <glm/gtc/quaternion.hpp>
//#include <glm/gtx/quaternion.hpp>
//#include <glm/gtc/matrix_transform.hpp>
//#include <glm/gtc/type_ptr.hpp>

#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <Eigen/Core>
#include <Eigen/Geometry>

//Eigen::Matrix4f

enum CameraType {
	ORTHO, FREE, SPHERE
};
enum CameraDirection {
	UP, DOWN, LEFT, RIGHT, FORWARD, BACK
};

#define degreesToRadians(angleDegrees) ((angleDegrees) * M_PI / 180.0)
#define radiansToDegrees(angleRadians) ((angleRadians) * 180.0 / M_PI)

template <class T>
Eigen::Matrix<T, 4, 4> perspective(double fovy, double aspect, double zNear, double zFar)
{
  typedef Eigen::Matrix<T, 4, 4> Matrix4;

  assert(aspect > 0);
  assert(zFar > zNear);

  double radf = degreesToRadians(fovy);

  double tanHalfFovy = tan(radf / 2.0);
  Matrix4 res = Matrix4::Zero();
  res(0, 0) = 1.0 / (aspect * tanHalfFovy);
  res(1, 1) = 1.0 / (tanHalfFovy);
  res(2, 2) = -(zFar + zNear) / (zFar - zNear);
  res(3, 2) = -1.0;
  res(2, 3) = -(2.0 * zFar * zNear) / (zFar - zNear);
  return res;
}

template <class T>
Eigen::Matrix<T, 4, 4> lookAt(Eigen::Matrix<T, 3, 1> const &eye,
                              Eigen::Matrix<T, 3, 1> const &center,
                              Eigen::Matrix<T, 3, 1> const &up)
{
  typedef Eigen::Matrix<T, 4, 4> Matrix4;
  typedef Eigen::Matrix<T, 3, 1> Vector3;

  Vector3 f = (center - eye).normalized();
  Vector3 u = up.normalized();
  Vector3 s = f.cross(u).normalized();
  u = s.cross(f);

  Matrix4 res;
  res << s.x(), s.y(), s.z(), -s.dot(eye), u.x(), u.y(), u.z(), -u.dot(eye), -f.x(), -f.y(), -f.z(),
      f.dot(eye), 0, 0, 0, 1;

  return res;
}

class Camera {
public:
	Camera();
	~Camera();

	void Reset();
	//This function updates the camera
	//Depending on the current camera mode, the projection and viewport matricies are computed
	//Then the position and location of the camera is updated
	void Update();

	//Given a specific moving direction, the camera will be moved in the appropriate direction
	//For a spherical camera this will be around the look_at point
	//For a free camera a delta will be computed for the direction of movement.
	void Move(CameraDirection dir);
	//Change the pitch (up, down) for the free camera
	void ChangePitch(float degrees);
	//Change heading (left, right) for the free camera
	void ChangeHeading(float degrees);

	//Change the heading and pitch of the camera based on the 2d movement of the mouse
	void Move2D(int x, int y);

	//Setting Functions
	//Changes the camera mode, only three valid modes, Ortho, Free, and Spherical
	void SetMode(CameraType cam_mode);
	//Set the position of the camera
	void SetPosition(Eigen::Vector3f pos);
	//Set's the look at point for the camera
	void SetLookAt(Eigen::Vector3f pos);
	//Changes the Field of View (FOV) for the camera
	void SetFOV(double fov);
	//Change the viewport location and size
	void SetViewport(int loc_x, int loc_y, int width, int height);
	//Change the clipping distance for the camera
	void SetClipping(double near_clip_distance, double far_clip_distance);

	void SetDistance(double cam_dist);
	void SetPos(int button, int state, int x, int y);

	//Getting Functions
	CameraType GetMode();
	void GetViewport(int &loc_x, int &loc_y, int &width, int &height);
	void GetMatricies(Eigen::Matrix4f &P, Eigen::Matrix4f &V, Eigen::Matrix4f &M);


	const GLfloat* getModelview() const;
	const GLfloat* getProjection() const;
	const GLfloat* getMvpmatrix() const;

	const Eigen::Matrix4f getModelview_glm() const;
	const Eigen::Matrix4f getProjection_glm() const;



	CameraType camera_mode;

	int viewport_x;
	int viewport_y;

	int window_width;
	int window_height;

	double aspect;
	double field_of_view;
	double near_clip;
	double far_clip;

	float camera_scale;
	float camera_heading;
	float camera_pitch;

	float max_pitch_rate;
	float max_heading_rate;
	bool move_camera;
	bool zoom_camera;

	Eigen::Vector3f camera_position;
	Eigen::Vector3f camera_position_delta;
	Eigen::Vector3f camera_look_at;
	Eigen::Vector3f camera_direction;

	Eigen::Vector3f camera_up;
	Eigen::Vector3f mouse_position;

	Eigen::Matrix4f projection;
	Eigen::Matrix4f view;
	Eigen::Matrix4f model;
	Eigen::Matrix4f MVP;

	float zoom;

};


//inline const GLfloat* Camera::getModelview() const{
//	return (GLfloat*)&view[0];
//}
//inline const GLfloat* Camera::getProjection() const{
//	return (GLfloat*)&projection[0];
//}
//inline const GLfloat* Camera::getMvpmatrix() const {
//	return (GLfloat*)&MVP[0];
//}
inline const Eigen::Matrix4f Camera::getModelview_glm() const{
	return view;
}
inline const Eigen::Matrix4f Camera::getProjection_glm() const{
	return projection;
}

#endif



















#if 0
/*****************************************************************************/
/**
 * @brief Camera class with OpenGL representation as transformation matrices.
 * @author Matthias Werner
 * @sa http://11235813tdd.blogspot.de/
 * @date 2013/04/26: Release.
 * @date 2013/04/02: Initial commit.
 * @sa http://www.morrowland.com/apron/tut_gl.php
 *****************************************************************************/

#ifndef CAMERA_H
#define CAMERA_H

#include "gl_globals.h"
#include <glm/glm.hpp>


/**
 * Camera Control Class
 * Reference: http://www.morrowland.com/apron/tut_gl.php
 */
class Camera
{
  public:
    Camera();
    ~Camera();

	void startMoving(int x, int y);
	void moveCamera(int x, int y);
	void zoom(int x, int y);
	void rotateX();
	void rotateY();

    void strafeCamera(float speed);
    void rotatePosition(float speed);
    void moveCamera(float speed);
    void distCamera(float speed);
    void rotate(float speed);
    void setupCamera( float pos_x,  float pos_y,  float pos_z, float pos_w,
                      float target_x, float target_y, float target_z,
                      float up_x,   float up_y,   float up_z);

    void advanceTargetZ(float z);
    void advancePositionZ(float z);
    void computeNormalMatrix(glm::mat3* mat);

    const glm::vec4& position_glm() const;
    const GLfloat* position() const;
    const Eigen::Vector3f& target() const;
    const Eigen::Vector3f& up() const;

    const GLfloat* modelview() const;
    const GLfloat* projection() const;
    const GLfloat* mvpmatrix() const;
    const GLfloat* modelview_inverse();

    const Eigen::Matrix4f modelview_glm() const;
    const Eigen::Matrix4f projection_glm() const;
    const Eigen::Matrix4f mvpmatrix_glm() const;
    const Eigen::Matrix4f modelview_inverse_glm();


    void applyProjection(float fov, int w, int h, float zNear=0.01f, float zFar=100.f);
    void applyProjection(float fov, float aspect, float zNear=0.01f, float zFar=100.f);
    void apply();

  private:
    glm::vec4 _pos;
    Eigen::Vector3f _target;
    Eigen::Vector3f _up;
    Eigen::Matrix4f _modelview;
    Eigen::Matrix4f _projection;
    Eigen::Matrix4f _mvpmatrix;
    Eigen::Matrix4f _mvinverse;

	int _oldX;
	int _oldY;
	float _phi;
	float _theta;
	float _radius;
	float _speed;
};

inline const glm::vec4& Camera::position_glm() const{
  return _pos;
}
inline const GLfloat* Camera::position() const{
  return (GLfloat*)&_pos.x;
}
inline const GLfloat* Camera::modelview() const{
  return (GLfloat*)&_modelview[0];
}
inline const GLfloat* Camera::projection() const{
  return (GLfloat*)&_projection[0];
}
inline const GLfloat* Camera::mvpmatrix() const {
  return (GLfloat*)&_mvpmatrix[0];
}
inline const GLfloat* Camera::modelview_inverse() {
  _mvinverse = glm::inverse(_modelview);
  return (GLfloat*)&_mvinverse[0];
}
inline const Eigen::Matrix4f Camera::modelview_glm() const{
  return _modelview;
}
inline const Eigen::Matrix4f Camera::projection_glm() const{
  return _projection;
}
inline const Eigen::Matrix4f Camera::mvpmatrix_glm() const {
  return _mvpmatrix;
}
inline const Eigen::Matrix4f Camera::modelview_inverse_glm() {
  _mvinverse = glm::inverse(_modelview);
  return _mvinverse;
}
inline const Eigen::Vector3f& Camera::target() const{
  return _target;
}
inline const Eigen::Vector3f& Camera::up() const{
  return _up;
}
inline void Camera::advanceTargetZ(float z)
{
  _target.z += z;
  if(_target.z>1.0f)
    _target.z=1.0f;
  if(_target.z<-1.0f)
    _target.z=-1.0f;
}
inline void Camera::advancePositionZ(float z)
{
  _pos.z += z;
}

#endif // CAMERA_H

#endif
