#pragma once

#include "PropertyDictionary.h"
#include "Spritesheet.h"
#include "StyleSheetTypes.h"
#include "Traits.h"

namespace Rml {

class Element;
class ElementDefinition;
class StyleSheetNode;
class Decorator;
class RenderManager;
class SpritesheetList;
class StyleSheetContainer;
class StyleSheetParser;
struct PropertySource;
struct Sprite;

using DecoratorPtrList = Vector<SharedPtr<const Decorator>>;

/**
    StyleSheet maintains a single stylesheet definition. A stylesheet can be combined with another stylesheet to create
    a new, merged stylesheet.
 */

class RMLUICORE_API StyleSheet final : public NonCopyMoveable {
public:
	~StyleSheet();

	/// Combines this style sheet with another one, producing a new sheet.
	UniquePtr<StyleSheet> CombineStyleSheet(const StyleSheet& sheet) const;
	/// Merges another style sheet into this.
	void MergeStyleSheet(const StyleSheet& sheet);

	/// Builds the node index for a combined style sheet.
	void BuildNodeIndex();

	/// Returns the named @decorator, or null if it does not exist.
	const NamedDecorator* GetNamedDecorator(const String& name) const;

	/// Returns the Keyframes of the given name, or null if it does not exist.
	/// @lifetime The returned pointer becomes invalidated whenever the style sheet is re-generated. Do not store this pointer or references to
	/// subobjects around.
	const Keyframes* GetKeyframes(const String& name) const;

	/// Get sprite located in any spritesheet within this stylesheet.
	/// @lifetime The returned pointer becomes invalidated whenever the style sheet is re-generated. Do not store this pointer or references to
	/// subobjects around.
	const Sprite* GetSprite(const String& name) const;

	/// Returns the compiled element definition for a given element and its hierarchy.
	SharedPtr<const ElementDefinition> GetElementDefinition(const Element* element) const;

	/// Finds whose definitions setting or clearing a class (is_class) or a pseudo class on the element can change.  The element's, and with
	/// it its descendants', when a selector requires the class or pseudo class of an element with the element's tag, id, attributes and other
	/// classes; its siblings' too when such a selector's compound is followed by a sibling combinator, or is in an inner selector such as
	/// :not()'s.  Both until the node index is built.
	void GetChangeReach(const Element* element, const String& name, bool is_class, bool& reaches_element, bool& reaches_siblings) const;

	/// Returns a list of instanced decorators from the declarations. The instances are cached for faster future retrieval.
	const DecoratorPtrList& InstanceDecorators(RenderManager& render_manager, const DecoratorDeclarationList& declaration_list,
		const PropertySource* decorator_source) const;

private:
	StyleSheet();

	// Root level node, attributes from special nodes like "body" get added to this node
	UniquePtr<StyleSheetNode> root;

	// The maximum specificity offset used in this style sheet to distinguish between properties in
	// similarly-specific rules, but declared on different lines. When style sheets are merged, the
	// more-specific style sheet (ie, coming further 'down' the include path) adds the offset of
	// the less-specific style sheet onto its offset, thereby ensuring its properties take
	// precedence in the event of a conflict.
	int specificity_offset;

	// Name of every @keyframes mapped to their keys
	KeyframesMap keyframes;

	// Name of every @decorator mapped to their specification
	NamedDecoratorMap named_decorator_map;

	// Name of every @spritesheet and underlying sprites mapped to their values
	SpritesheetList spritesheet_list;

	// Map of all styled nodes, that is, they have one or more properties.
	StyleSheetIndex styled_node_index;

	// The nodes that require each class and each pseudo class, and whether they are indexed: built with the node index.
	SelectorRequirementIndex class_index;
	SelectorRequirementIndex pseudo_class_index;
	bool requirement_index_built = false;

	// Index of node sets to element definitions.
	using ElementDefinitionCache = UnorderedMap<StyleSheetIndex::NodeList, SharedPtr<const ElementDefinition>>;
	mutable ElementDefinitionCache node_cache;

	// Cached decorator instances.
	using DecoratorCache = UnorderedMap<String, Vector<SharedPtr<const Decorator>>>;
	mutable DecoratorCache decorator_cache;

	friend Rml::StyleSheetParser;
	friend Rml::StyleSheetContainer;
};

} // namespace Rml
