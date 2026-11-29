#pragma once

#include <string>
#include <regex>
#include <map>
#include <iostream>
#include <sstream>

#include "GLSLType.h"

namespace pge {
	using std::string;
	using string_map = std::map<string, string>;
	using int_range = std::pair<int, int>;
	using stream = std::basic_ostream<char, std::char_traits<char>>;

	class DataType;

	using Variable = std::pair<string, DataType*>;
	using Variables = std::map<string, std::pair<DataType*, int>>;

	class DataType {
	public:

		const bool manual;

		DataType(bool manual) : manual(manual) {}

		virtual int getSize() const = 0;

		virtual void getUniformMap(string& name, string_map& dst) const = 0;
		virtual int align430(int current) const = 0;
		bool getRange(string name, int index, int& start, int& size) const;

		virtual bool operator==(const DataType& other) const = 0;
		virtual inline stream& operator<<(stream& os) const = 0;


		inline string toString() const {
			std::ostringstream stream;
			this->operator<<(stream);
			return stream.str();
		}

		class Primitive;
		class Vec;
		class Matrix;
		class Array;
		class Sampler;
		class Image;
		class CustomType;
		class BufferReference;
		class Struct;
		class PushConstants;


		static int getAlignment(int current, int size) {
			int i = current % 16;
			switch (size) {
			case 4: return i == 0 ? current : current + 16 - i;
			case 3: return (i == 0 || i == 4) ? current : current + 16 - i;
			case 2: return (i != 12) ? current : current + 4;
			default: return current;
			}
		}
	};

	class DataType::Primitive : public DataType {
	public:
		const GLSLType& type;

		Primitive(const GLSLType& type, bool manual) : DataType(manual), type(type){}

		int getSize() const override { return type.getBytes(); }

		void getUniformMap(string& name, string_map& dst) const override {
			dst[name] = type.getName();
		}
		int align430(int current) const override { return current; }

		bool operator==(const DataType& other) const override {
			if (const Primitive* p = dynamic_cast<const Primitive*>(&other)) return p->type == type;
			else return false;
		}

		inline stream& operator<<(stream& os) const override {
			return os << type.getName();
		}
	};

	class DataType::Vec : public DataType {
	public:
		const GLSLType& type;
		const int length;

		Vec(const GLSLType& type, int length, bool manual) : DataType(manual), type(type), length(length) {}


		int getSize() const override { return type.getBytes() * length; }

		void getUniformMap(string& name, string_map& dst)const  override {
			dst[name] = toString();
		}
		int align430(int current) const override { return getAlignment(current, length); }


		bool operator==(const DataType& other) const override {
			if (const Vec* p = dynamic_cast<const Vec*>(&other)) return p->type == type && p->length == length;
			else return false;
		}

		inline stream& operator<<(stream& os) const override {
			return os << type.getSymbol() << "vec" << length;
		}

		const inline static std::regex regex = std::regex("[biud]?vec[234]");;
	};

	class DataType::Matrix : public DataType {
	public:
		const GLSLType& type;
		const int rows, columns;

		Matrix(const GLSLType& type, int rows, int columns, bool manual) : DataType(manual), type(type), rows(rows), columns(columns) {}


		int getSize() const override { return type.getBytes() * (rows == 3 ? 4 : rows) *columns; }

		void getUniformMap(string& name, string_map& dst) const override {
			dst[name] = toString();
		}
		int align430(int current) const override { return getAlignment(current, rows); }

		bool operator==(const DataType& other) const override {
			if (const Matrix* p = dynamic_cast<const Matrix*>(&other)) return p->type == type && p->rows == rows && p->columns == columns;
			else return false;
		}

		inline stream& operator<<(stream& os) const override {
			os << type.getSymbol() << "mat";
			if (rows == columns) return os << rows;
			else return os << columns << 'x' << rows;
		}

		const inline static std::regex regex = std::regex("d?mat[234](x[234])?");
	};


	class DataType::Array : public DataType {
	private:
		int size;

	public:
		const DataType* type;
		const string typeString;
		const int length, elementSize;

		Array(DataType* type, string typeString, int length, bool manual) : DataType(manual), type(type), typeString(typeString), length(length), elementSize(type->align430(type->getSize())) {
			size = elementSize * (length - 1) + type->getSize();
		}

		int getSize() const override { return size; }

		void getUniformMap(string& name, string_map& dst) const override {
			dst[name] = typeString;
		}
		int align430(int current) const override { return type->align430(current); }

		bool getOffset(int index, int& offset) const {
			if (0 <= index && index < length) {
				offset = elementSize * index;
				return true;
			}
			else return false;
		}

		bool operator==(const DataType& other) const override {
			if (const Array* p = dynamic_cast<const Array*>(&other)) return p->type == type && p->length == length;
			else return false;
		}

		inline stream& operator<<(stream& os) const override {
			return os << typeString;
		}
	};

	class DataType::Sampler : public DataType {

	public:
		const GLSLType& type;

		Sampler(const GLSLType& type, bool manual) : DataType(manual), type(type) {}

		int getSize() const override { return 4; }

		void getUniformMap(string& name, string_map& dst) const override {
			dst[name] = toString();
		}
		int align430(int current) const override { return current; }

		bool operator==(const DataType& other) const override {
			if (const Sampler* p = dynamic_cast<const Sampler*>(&other)) return p->type == type;
			else return false;
		}

		inline stream& operator<<(stream& os) const override {
			return os << type.getSymbol() << "sampler2D";
		}

		const inline static std::regex regex = std::regex("[iu]?sampler((1D|2D|2DMS|Cube)(Array)?)|3D|Buffer|2DRect");
	};

	class DataType::Image : public DataType {

	public:
		const GLSLType& type;
		const uint8_t qualifiers;
		const string format;

		Image(const GLSLType& type, uint8_t qualifiers, string format, bool manual) : DataType(manual), type(type), qualifiers(qualifiers), format(format) {}

		int getSize() const override { return 4; }

		bool isCoherent() const { return qualifiers & 1; }
		bool isVolatile() const { return qualifiers & 2; }
		bool isRestrict() const { return qualifiers & 4; }
		bool isReadonly() const { return qualifiers & 8; }
		bool isWriteonly() const { return qualifiers & 16; }

		void getUniformMap(string& name, string_map& dst) const override {
			dst[name] = toString();
		}
		int align430(int current) const override { return current; }

		bool operator==(const DataType& other) const override {
			if (const Image* p = dynamic_cast<const Image*>(&other)) return p->type == type && p->format == format;
			else return false;
		}

		inline stream& operator<<(stream& os) const override {
			return os << type.getSymbol() << "image2D";
		}

		static Image* fromQualifiers(const GLSLType& type, const string_map& params, bool manual) {
			uint8_t quals;
			string format;
			for (auto& [key, _] : params) {
				if (key == "coherent") quals |= 1;
				else if (key == "volatile") quals |= 2;
				else if (key == "restrict") quals |= 4;
				else if (key == "readonly") quals |= 8;
				else if (key == "writeonly") quals |= 16;
				else if (key[0] == 'r') format = key;
			}
			return new Image(type, quals, format, manual);
		}

		const inline static std::regex regex = std::regex("[iu]?image((1D|2D|2DMS|Cube)(Array)?)|3D|Buffer|2DRect");
	};

	class DataType::CustomType : public DataType {
	public:
		const string name;
		CustomType(string name, bool manual) : DataType(manual), name(name) {}
	};



	class DataType::BufferReference : public DataType {

	public:
		const string name;
		const Variable variable;

		BufferReference(const string name, const Variable variable, bool manual) : DataType(manual), name(name), variable(variable) {}

		int getSize() const override { return 8; }

		void getUniformMap(string& name, string_map& dst) const override {
			dst[name] = "int64_t";
		}
		int align430(int current) const override { return current; }

		bool operator==(const DataType& other) const override {
			if (const BufferReference* p = dynamic_cast<const BufferReference*>(&other)) return p->variable == variable;
			else return false;
		}

		inline stream& operator<<(stream& os) const override {
			return os << "BufferReference(" << variable.second << ' ' << variable.first << ")";
		}
	};

	class DataType::Struct : public CustomType {
	private:
		int min = 0, max = 255;

	public:

		Variables variables;

		Struct(string name, Variables variables, bool manual) : CustomType(name, manual), variables(variables) {
			for (auto& [_, type] : variables) {
				min = std::min(min, type.second);
				max = std::max(max, type.second);
			}
		}

		int getMin() const { return min; }
		int getMax() const { return max; }
		int getSize() const override { return max - min; }

		void getUniformMap(string& name, string_map& dst) const override {
			for (auto& [varName, variable] : variables) {
				auto fullName = name.empty() ? varName : (name + "." + varName);
				variable.first->getUniformMap(fullName, dst);
			}
		}
		int align430(int current) const override {
			auto first = (*variables.begin());
			return first.second.first->align430(current);
		}

		bool operator==(const DataType& other) const override {
			if (const Struct* s = dynamic_cast<const Struct*>(&other)) {
				for(auto& [key, value] : variables) {
					auto pos = s->variables.find(key);
					if (pos == s->variables.end() || pos->second != value) return false;
				}
				return true;
			}
			else return false;
		}

		inline stream& operator<<(stream& os) const override {
			os << "Struct(";

			const auto& lastKey = variables.end()->first;
			for (auto& [key, _] : variables) {
				os << key;
				if(lastKey != key) os << ", ";
			}

			return os << ")";
		}
	};

	class DataType::PushConstants : public Struct {

	};
}
