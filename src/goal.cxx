#include "goal.hxx"
#include "query.hxx"

namespace s = schema;

struct GoalOperation {
	[[= s::string()]] std::string type;
	[[= s::string().coerce().optional()]] std::optional<std::string> spec;
	[[= s::string().optional()]] std::optional<std::string> reason;
	[[= s::string().optional()]] std::optional<std::string> groupId;
	[[= s::string().optional()]] std::optional<std::string> path;
	[[= s::boolean().coerce().defaultTo(false)]] bool minimal;
	[[= s::array(s::js_value()).optional()]] std::optional<std::vector<Value>> packages;
};

struct GoalOptions {
	[[= s::boolean().coerce().defaultTo(false)]] bool allowErasing;
	[[= s::array(s::object<GoalOperation>())]] std::vector<GoalOperation> operations;
};

libdnf5::transaction::TransactionItemReason requireReason(const GoalOperation &op) {
	if (!op.reason.has_value())
		throw std::runtime_error("'reason' is required");

	return libdnf5::transaction::transaction_item_reason_from_string(op.reason.value());
}

void createGoal(libdnf5::Goal &goal, const Object &rawOptions) {
	Env env = rawOptions.Env();
	GoalOptions options = s::parse<GoalOptions>(rawOptions);

	goal.set_allow_erasing(options.allowErasing);

	for (const auto &op : options.operations) {
		const std::string type = op.type;
		const std::string spec = op.spec.value_or("");

		libdnf5::GoalJobSettings settings = libdnf5::GoalJobSettings();

		if (type == "debug_install")
			goal.add_debug_install(spec, settings);
		else if (type == "downgrade")
			goal.add_downgrade(spec, settings);
		else if (type == "group_install")
			goal.add_group_install(spec, requireReason(op), settings);
		else if (type == "group_remove")
			goal.add_group_remove(spec, requireReason(op), settings);
		else if (type == "group_upgrade")
			goal.add_group_upgrade(spec, settings);
		else if (type == "install")
			goal.add_install(spec, settings);
		else if (type == "module_disable")
			goal.add_module_disable(spec, settings);
		else if (type == "module_enable")
			goal.add_module_enable(spec, settings);
		else if (type == "module_reset")
			goal.add_module_reset(spec, settings);
		else if (type == "provide_install")
			goal.add_provide_install(spec, settings);
		// else if (type == "redo_transaction")
		// 	goal.add_redo_transaction();
		else if (type == "reinstall")
			goal.add_reinstall(spec, settings);
		// else if (type == "revert_transactions")
		// 	goal.add_revert_transactions();
		else if (type == "remove")
			goal.add_remove(spec, settings);
		else if (type == "rpm_distro_sync")
			goal.add_rpm_distro_sync(settings);
		else if (type == "rpm_downgrade")
			goal.add_rpm_downgrade(spec, settings);
		else if (type == "rpm_install")
			goal.add_rpm_install(spec, settings);
		else if (type == "rpm_install_or_reinstall") {
			if (!op.packages.has_value())
				throw Error::New(env, "Missing 'packages' for 'rpm_install_or_reinstall' operation");

			libdnf5::rpm::PackageSet package_set(base);

			for (const auto &pkg : createPackageQuery(op.packages.value()))
				package_set.add(pkg);

			goal.add_rpm_install_or_reinstall(package_set, settings);
		} else if (type == "rpm_reason_change") {
			if (!op.groupId.has_value())
				throw Error::New(env, "Missing 'groupId' for 'rpm_reason_change' operation");

			goal.add_rpm_reason_change(spec, requireReason(op), op.groupId.value(), settings);
		} else if (type == "rpm_reinstall")
			goal.add_rpm_reinstall(spec, settings);
		else if (type == "rpm_remove")
			goal.add_rpm_remove(spec, settings);
		else if (type == "rpm_upgrade")
			goal.add_rpm_upgrade(spec, settings, op.minimal);
		else if (type == "serialized_transaction") {
			if (!op.path.has_value())
				throw Error::New(env, "Missing 'path' for 'serialized_transaction' operation");

			goal.add_serialized_transaction(op.path.value(), settings);
		} else if (type == "upgrade")
			goal.add_upgrade(spec, settings);
		else
			throw Error::New(env, "Invalid operation: " + type);
	}
}
