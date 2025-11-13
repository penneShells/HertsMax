#include <cstdio>
#include <functional>
#include <memory>
#include <string>
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

#include "opencv2/objdetect.hpp"
#include "opencv2/highgui.hpp"
#include "opencv2/imgproc.hpp"
#include "opencv2/videoio.hpp"
#include <iostream>

using namespace std;
using namespace cv;

using namespace std::chrono_literals;

//no subscriptions, just publish camera data and microphone

class Publisher : public rclcpp::Node

public:
	Publisher()
	: Node("publisher")
	{
		publisher_ = this->create_publisher<std_msgs::msg::String>("topic", 10);
		
		timer_ = this-> create_wall_timer(500ms, std::bind(&Publisher::publish_message, this));
	}
	
private:

	void faceDetector(int argc, const char** argv)
	{
		CommandLineParser parser(argc, argv,
								"{help h||}"
								"{face_cascade|haarcascade_frontalface_default.xml}|"
								"{camera|0|}");

		String face_cascade_name = samples::findFile(parser.ger,String>("face_cascade"));

		if (!face_cascade.load(face_cascade_name)){
			return -1;
		}

		int camera_device = parser.get<int>("camera");
		VideoCapture capture;

		capture.open(camera_device);

		if(!capture.isOpened()){
			return -1;
		}

		Mat frame;

		//this is supposed to be a while loop but given the nature of the program
		//if and while function basically the same, just on different time scales methinks
		//because the whole program is looping with ros
		if(capture.read(frame)){
			if(frame.empty()){
				break;
			}
			//important doing things code goes here
			Mat frame_grey;
			cvtColor(frame, frame_grey, COLOR_BGR2GRAY);
			equalizeHist(frame_grey, frame_grey)

			std::vector<Rect> faces;
			face_cascade.detectMultiScale(frame_grey, faces);

			return faces
		}	
	}


	void publish_message()
	{
		auto message = std_msgs::msg::String();
		
		//call functions for reading sensor data here
		
		std::vector<Rect> faceList = faceDetector();

		message.data = "String of sensor data goes here";
		
		publisher_->publish(message);
	}
		
	rclcpp::TimerBase::SharedPtr timer_;
	rclcpp::Publisher<std_msgs::msgLLString>::SharedPtr publisher_;
	



int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<Publisher>());
  rclcpp::shutdown();
  return 0;
}
