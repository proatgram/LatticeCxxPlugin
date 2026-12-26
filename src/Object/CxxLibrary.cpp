module;

#include <yaml-cpp/yaml.h>

module LatticeCxxPlugin.CxxLibrary;

import Lattice.Registry;
import Lattice.IFactory;

using namespace LatticeCxxPlugin;

CxxLibrary::CxxLibrary(Constructable constructable, const std::string &identifier) :
    Lattice::Object::ILibrary(constructable, identifier) {}

auto CxxLibrary::Configure() -> void {
    AddStep(Step::Create(shared_from_this()->GetCapability<Schedulable>().value(), []() -> bool {
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        return true;
    }, "id", StepDescription("Testing", "building")));
}

CxxLibraryFactory::CxxLibraryFactory(Constructable) {}

auto CxxLibraryFactory::Create(const std::string &identifier, const std::optional<std::string> &objectData) -> std::shared_ptr<Lattice::Object::ILibrary> {
    std::shared_ptr<CxxLibrary> cxxLibrary = std::make_shared<CxxLibrary>(CxxLibrary::Constructable(), identifier);

    YAML::Node yaml = YAML::Load(objectData.value_or(""));

    if (yaml["properties"] && yaml["properties"]["public"]) {
        for (YAML::const_iterator it = yaml["properties"]["public"].begin(); it != yaml["properties"]["public"].end(); it++) {
            std::string propertyID = it->first.as<std::string>("LATTICE_PROPERTY_INVALID");
            if (auto factory = Lattice::Registry::GetInstance()->Query<std::shared_ptr<Lattice::IFactory<Lattice::Object::Properties::IProperty>>>(propertyID).value_or(nullptr); factory) {
                std::println("Found public property: {}", propertyID);
                cxxLibrary->AddPublicProperty(propertyID, factory->Create(propertyID, YAML::Dump(it->second)));
            }
        }
    }
    if (yaml["properties"] && yaml["properties"]["private"]) {
        for (YAML::const_iterator it = yaml["properties"]["public"].begin(); it != yaml["properties"]["public"].end(); it++) {
            std::string propertyID = it->first.as<std::string>("LATTICE_PROPERTY_INVALID");
            if (auto factory = Lattice::Registry::GetInstance()->Query<std::shared_ptr<Lattice::IFactory<Lattice::Object::Properties::IProperty>>>(propertyID).value_or(nullptr); factory) {
                std::println("Found private property: {}", propertyID);
                cxxLibrary->AddPrivateProperty(propertyID, factory->Create(propertyID, YAML::Dump(it->second)));
            }
        }
    }

    cxxLibrary->Configure();

    return cxxLibrary;
}
