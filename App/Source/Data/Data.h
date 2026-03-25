#pragma once
#include "Database/Database.h"
#include "Common/TaskQueue.h"

#include <vector>
#include <cstdint>
#include <cstring>
#include <memory>
#include <string>

struct Brand
{
	int ID;
	std::string Name;
	std::string City;
	std::string Country;
	std::shared_ptr<Core::Image> Texture;
};

struct Model
{
	int ID;
	int BrandID;
	std::string Name;
	int Pk;
	std::string Type;
	int ModelTypeID;
};

class ModelData : public BaseData {
public:
	std::vector<Model> rows;
	const char* Query() override {
		return R"(
        SELECT 
            mt.ID AS ID,
            m.ID AS Merk_ID,
            m.Merk AS MerkNaam,
            m.Stad_ID,
            m.imige,
            mo.ID AS Model_ID,
            mo.Model AS ModelNaam,
            t.ID AS Type_ID,
            t.Type AS TypeNaam,
            mt.Pk,
			mt.ID AS ModelTypeID
        FROM tblMerk m
        JOIN tblModel mo ON mo.Merk_ID = m.ID
        JOIN tblmodeltype mt ON mt.Model_ID = mo.ID
        JOIN tblType t ON t.ID = mt.Type_ID )";
	}

	void load(sql::ResultSet& res) override {
		while (res.next()) {
			int id =  res.getInt("ID");
			int merk_id = res.getInt("Merk_ID");
			std::string name = static_cast<std::string>(res.getString("ModelNaam"));
			int pk = res.getInt("Pk");
			std::string type = static_cast<std::string>(res.getString("TypeNaam"));
			int modelTypeID = res.getInt("ModelTypeID");

			rows.emplace_back(
				id, merk_id, std::move(name), pk, std::move(type), modelTypeID
			);
		}
	}
};

template <>
void ProcedureBinder<Model>::BindParameters(sql::CallableStatement* stmt) const {
	stmt->setInt(1, data.ModelTypeID);
	stmt->setInt(2, data.Pk);
}

template <>
void ProcedureBinder<Model>::BindInsertParameters(sql::CallableStatement* stmt) const {
	stmt->setString(1, data.Type);
	stmt->setString(2, data.Name);
	stmt->setInt(3, data.BrandID);
	stmt->setInt(4, data.Pk);
}

template <>
void ProcedureBinder<Model>::BindDeleteParameters(sql::CallableStatement* stmt) const {
	stmt->setInt(1, data.ModelTypeID);
}

class BrandData : public BaseData {
public:
	std::vector<Brand> rows;

	const char* Query() override {
		return R"(
        SELECT 
            m.ID AS MerkID,
            m.Merk AS MerkNaam,
            s.Stad AS StadNaam,
            l.Land AS LandNaam,
            m.imige
        FROM tblMerk m
        JOIN tblStad s ON m.Stad_ID = s.ID
        JOIN tblLand l ON s.Land_id = l.ID
    )";
	}

	void load(sql::ResultSet& res) override {
		while (res.next()) {
			int id = res.getInt(1);
			std::string merk = static_cast<std::string>(res.getString(2));
			std::string city = static_cast<std::string>(res.getString(3));
			std::string country = static_cast<std::string>(res.getString(4));


			std::unique_ptr<std::istream> blobStream(res.getBlob(5));

			std::vector<std::uint8_t> blob;
			if (blobStream) {
				blobStream->seekg(0, std::ios::end);
				std::streampos end = blobStream->tellg();
				if (end > 0) {
					const size_t size = static_cast<size_t>(end);
					blob.resize(size);
					blobStream->seekg(0, std::ios::beg);
					blobStream->read(reinterpret_cast<char*>(blob.data()), static_cast<std::streamsize>(size));
				}
			}

			std::shared_ptr<Core::Image> texture;

			if (!blob.empty()) {
				uint32_t width = 0, height = 0;
				void* decoded = Core::Image::Decode(blob.data(), blob.size(), width, height);
				if (decoded && width && height) {
					const size_t bytes = static_cast<size_t>(width) * static_cast<size_t>(height) * 4;
					std::vector<std::uint8_t> pixels(bytes);
					std::memcpy(pixels.data(), decoded, bytes);

					texture = InvokeOnMainThread([w = width, h = height, px = std::move(pixels)]() -> std::shared_ptr<Core::Image> {
						return std::make_shared<Core::Image>(w, h, Core::ImageFormat::RGBA, px.data());
					});

					Core::Image::FreeDecoded(decoded);
				}
			}

			rows.emplace_back(
				Brand{ id, std::move(merk), std::move(city), std::move(country) , std::move(texture)}
			);
		}
	}
};