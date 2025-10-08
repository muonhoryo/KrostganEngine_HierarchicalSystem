#pragma once


template <typename TCollectionType, typename TElementsType>
static bool Contains(const TCollectionType& collection, TElementsType const& element) {
	for (TElementsType const& el : collection) {
		if (el == element) {
			return true;
		}
	}
	return false;
}

/// Return true if element was removed
/// </summary>
/// <typeparam name="TCollectionsType"></typeparam>
/// <typeparam name="TElementsType"></typeparam>
/// <param name="list"></param>
/// <param name="elementToRem"></param>
/// <returns></returns>
template <typename TCollectionType, typename TElementsType>
static bool Remove(TCollectionType& collection, TElementsType const& elementToRem) {
	auto it = collection.begin();
	auto end = collection.end();
	for (;it != end;++it) {
		if ((*it) == elementToRem) {
			collection.erase(it);
			return true;
		}
	}
	return false;
}