#pragma once

#include <span>
#include <libdnf5/comps/group/query.hpp>
#include "common.hxx"
#include <napi-schema.hxx>

using libdnf5::sack::QueryCmp;

namespace s = schema;

constexpr auto QueryValueSchema = s::variant(s::array(s::string().coerce()), s::string().coerce());

struct AdvisoryQueryFilter {
	[[= s::string()]] std::string filter;
	[[= QueryValueSchema]] std::variant<std::vector<std::string>, std::string> value;
	[[= s::string().coerce()]] std::string cmp = "eq";
};

libdnf5::advisory::AdvisoryQuery createAdvisoryQuery(const std::vector<AdvisoryQueryFilter> &filters);

inline libdnf5::advisory::AdvisoryQuery createAdvisoryQuery(const Value &value) {
	return createAdvisoryQuery(s::array(s::object<AdvisoryQueryFilter>()).parse(value));
}

struct PackageQueryFilter {
	[[= s::string()]] std::string type;
	[[= QueryValueSchema]] std::variant<std::vector<std::string>, std::string> value = "";
	[[= s::string().coerce()]] std::string cmp = "eq";
	[[= s::number().coerce().defaultTo(1)]] int64_t limit;
	[[= s::boolean().coerce().defaultTo(false)]] bool exact_evr;
	[[= s::number().coerce().defaultTo(0)]] time_t timestamp;
	[[= s::array(s::object<AdvisoryQueryFilter>()).optional()]] std::optional<std::vector<AdvisoryQueryFilter>>
		advisories;
	[[= s::array(s::object<PackageQueryFilter>())]] std::vector<PackageQueryFilter> na_from = {};
};

struct GroupQueryFilter {
	[[= s::string()]] std::string type;
	[[= QueryValueSchema]] std::variant<std::vector<std::string>, std::string> value = "";
	[[= s::string().coerce()]] std::string cmp = "eq";
	[[= s::boolean().coerce().defaultTo(true)]] bool enabled;
};

libdnf5::comps::GroupQuery createGroupQuery(const std::vector<GroupQueryFilter> &filters);

inline libdnf5::comps::GroupQuery createGroupQuery(const std::vector<Value> &filterValues) {
	std::vector<GroupQueryFilter> filters;
	filters.reserve(filterValues.size());
	for (unsigned int i = 0; i < filterValues.size(); i++) {
		Value _filter = filterValues[i];

		if (_filter.IsString()) {
			Object newFilter = Object::New(_filter.Env());
			newFilter.Set("type", _filter.As<String>());
			_filter = newFilter;
		}

		filters.push_back(s::parse<GroupQueryFilter>(_filter));
	}

	return createGroupQuery(filters);
}

inline libdnf5::comps::GroupQuery createGroupQuery(const CallbackInfo &args) {
	std::vector<Value> filters;
	filters.reserve(args.Length());

	for (unsigned int i = 0; i < args.Length(); i++)
		filters.push_back(args[i]);

	return createGroupQuery(filters);
}

libdnf5::rpm::PackageQuery createPackageQuery(const std::vector<PackageQueryFilter> &filters);

inline libdnf5::rpm::PackageQuery createPackageQuery(const std::vector<Value> &filterValues) {
	std::vector<PackageQueryFilter> filters;
	filters.reserve(filterValues.size());
	for (unsigned int i = 0; i < filterValues.size(); i++) {
		Value _filter = filterValues[i];

		if (_filter.IsString()) {
			Object newFilter = Object::New(_filter.Env());
			newFilter.Set("type", _filter.As<String>());
			_filter = newFilter;
		}

		filters.push_back(s::parse<PackageQueryFilter>(_filter));
	}

	return createPackageQuery(filters);
}

inline libdnf5::rpm::PackageQuery createPackageQuery(const CallbackInfo &args) {
	std::vector<Value> filters;
	filters.reserve(args.Length());

	for (unsigned int i = 0; i < args.Length(); i++)
		filters.push_back(args[i]);

	return createPackageQuery(filters);
}

inline libdnf5::rpm::PackageQuery createPackageQuery(const Array &array) {
	std::vector<Value> filters;
	filters.reserve(array.Length());

	for (unsigned int i = 0; i < array.Length(); i++)
		filters.push_back(array[i]);

	return createPackageQuery(filters);
}
