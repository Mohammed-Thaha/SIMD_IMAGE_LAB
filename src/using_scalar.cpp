#include<iostream>
#include<cstddef>
#include<chrono>


#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

void convert_to_gray_scale(unsigned char* image,size_t image_pixel_count){
	for(size_t i=0;i<image_pixel_count;i++){
		unsigned char red=image[i*3+0];
		unsigned char green=image[i*3+1];
		unsigned char blue=image[i*3+2];

		unsigned char gray=static_cast<unsigned char>((0.299f*red)+(0.587f*green)+(0.114f*blue));

		image[i*3+0]=gray;
		image[i*3+1]=gray;
		image[i*3+2]=gray;
	}
}

int main(){
	int width,height,channels;

	unsigned char* image=stbi_load(
		IMAGE_DIR "/natural.jpg",
		&width,
		&height,
		&channels,
		3);

	if(image==nullptr){
		std::cerr<<"Image loading failed:"<<stbi_failure_reason()<<"\n";
		return 1;
	}

	const size_t image_pixel_count=static_cast<size_t>(width)*height;
	
	auto grayscale_start=std::chrono::high_resolution_clock::now();

	convert_to_gray_scale(image,image_pixel_count);

	auto grayscale_end=std::chrono::high_resolution_clock::now();

	double elapsed_time=std::chrono::duration<double,std::milli>(grayscale_end-grayscale_start).count();

	std::cout<<"GrayScale converstion time: "<<elapsed_time<<"\n";

	std::cout<<"GrayScale conversion completed\n";
	
	int success=stbi_write_png(
		IMAGE_DIR "/grayscale_scalar.png",
		width,
		height,
		3,
		image,
		width*3
	);


	if(!success){
		std::cout<<"failed";
	}

	stbi_image_free(image);

	return success?0:1;
}
