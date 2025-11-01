#include <iostream>
#include "bufferLayout.h"



BufferLayout::BufferLayout(std::initializer_list<std::pair<VertexAttribPointerType, int>> attribs)
{
	for (const auto& attrib : attribs) {
		//std::cout << attrib.second << std::endl;
		BufferLayout::Add<float>(attrib.second);
	}
	_stride = 0;
}

BufferLayout::~BufferLayout(){


}

template<typename T>
inline void BufferLayout::Add(int count, bool normalized){
	VertexAttribPointerType type;

	// check if T type is float
	if constexpr (std::is_same_v<T, float>) {
		type = VertexAttribPointerType::Float;
		_stride += sizeof(float) * count;
	}
	else if constexpr (std::is_same_v<T, int>) {
		type = VertexAttribPointerType::Int;
		_stride += sizeof(int) * count;
	}
	else if constexpr (std::is_same_v<T, double>) {
		type = VertexAttribPointerType::Double;
		_stride += sizeof(double) * count;
	}
	else {
		return;
	}

	_elements.emplace_back(BufferElement{ type, count, normalized });
}

//???? Explicit template instantiations
template void BufferLayout::Add<float>(int, bool);
template void BufferLayout::Add<int>(int, bool);
template void BufferLayout::Add<unsigned int>(int, bool);
template void BufferLayout::Add<unsigned char>(int, bool);
template void BufferLayout::Add<double>(int, bool);