#pragma once

#include <deque>

#include "../objects/Deletable.h"

namespace pge {

	class DeletionQueue {

	private:
		inline static DeletionQueue* GLOBAL = NULL;

	protected:
		std::deque<Deletable*> malloced;
		std::deque<Deletable*> scoped = {};

	public:
		DeletionQueue& push(Deletable& deletable) {
			scoped.push_back(&deletable);
			return *this;
		}

		DeletionQueue& pushMalloced(Deletable* deletable) {
			malloced.push_back(deletable);
			return *this;
		}

		void flush() {
			for (Deletable* element : scoped) element->del();
			for (Deletable* element : malloced) {
				element->del();
				delete element;
			}
			scoped.clear();
			malloced.clear();
		}

		static inline DeletionQueue* getGlobal() { return GLOBAL; }

		static inline void setGlobal(DeletionQueue* queue) {
			if(GLOBAL) GLOBAL->flush();
			GLOBAL = queue;
		}
	};


}
